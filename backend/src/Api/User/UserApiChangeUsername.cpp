#include "UserApi.hpp"

#include <map>
#include <mutex>
#include <optional>
#include <string>
#include <utility>

#include "../../../../shared/src/Structs/User.h"
#include "../../Util/HttpUtils.h"
#include "../../Util/JsonUtil.h"
#include "../../models/Users.h"

using namespace drogon::orm;

namespace api::v1 {

void UserApi::changeUsername(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  auto auth = AuthenticateUser(req, json, callback, false);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;
  const std::string oldUsername = dbUser.getValueOfUsername();

  std::string newUsername;
  if (json->isMember("new_username")) {
    newUsername = (*json)["new_username"].asString();
  } else if (json->isMember("newUsername")) {
    newUsername = (*json)["newUsername"].asString();
  } else if (json->isMember("username") && auth->isSessionAuth) {
    newUsername = (*json)["username"].asString();
  }

  if (newUsername.empty()) {
    Json::Value err;
    err["error"] = "New username cannot be empty";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  if (oldUsername == newUsername) {
    Json::Value resp;
    resp["message"] = "Username unchanged";
    resp["username"] = newUsername;
    auto res = HttpResponse::newHttpJsonResponse(resp);
    SetCodeAndHeaders(res, req, callback, k200OK);
    return;
  }

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  try {
    auto existing =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, newUsername));
    if (existing.getId()) {
      Json::Value err;
      err["error"] = "Username already taken";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k409Conflict);
      return;
    }
  } catch (const UnexpectedRows &) {
    // Available
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error checking username availability: "
              << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  dbUser.setUsername(newUsername);
  try {
    size_t count = mapper.update(dbUser);
    auto updatedUser =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, newUsername));

    //std::println("Updated DB username: {}", updatedUser.getValueOfUsername());
    //std::println("mapper.update affected rows: {}", count);
    users.erase(oldUsername);
  } catch (const DrogonDbException &e) {
    //std::println("mapper.update threw DrogonDbException: {}", e.base().what());
    LOG_ERROR << "Database error updating username: " << e.base().what();
    std::string errStr = e.base().what();
    if (errStr.find("unique") != std::string::npos ||
        errStr.find("duplicate") != std::string::npos) {
      Json::Value err;
      err["error"] = "Username already taken";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k409Conflict);
      return;
    }
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  auto session = req->session();
  if (session && auth->isSessionAuth) {
    session->modify<std::string>("username", [&](std::string &currentUsername) {
      currentUsername = newUsername;
    });
  }

  Json::Value resp;
  resp["message"] = "Username successfully updated";
  resp["username"] = newUsername;
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

}
