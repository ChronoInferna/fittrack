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

void UserApi::updateAccount(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  bool hasUpdates = false;
  std::string newUsername;
  if (json->isMember("new_username")) {
    newUsername = (*json)["new_username"].asString();
    hasUpdates = true;
  } else if (json->isMember("newUsername")) {
    newUsername = (*json)["newUsername"].asString();
    hasUpdates = true;
  }

  std::string newPassword;
  if (json->isMember("new_password")) {
    newPassword = (*json)["new_password"].asString();
    hasUpdates = true;
  } else if (json->isMember("newPassword")) {
    newPassword = (*json)["newPassword"].asString();
    hasUpdates = true;
  }

  std::optional<std::string> newOrg;
  if (json->isMember("organization")) {
    newOrg = (*json)["organization"].asString();
    hasUpdates = true;
  }

  std::optional<std::string> newType;
  if (json->isMember("account_type")) {
    if ((*json)["account_type"].isString()) {
      newType = (*json)["account_type"].asString();
      hasUpdates = true;
    }
  } else if (json->isMember("type")) {
    if ((*json)["type"].isInt()) {
      newType = ((*json)["type"].asInt() == 1) ? "gym" : "user";
      hasUpdates = true;
    } else if ((*json)["type"].isString()) {
      newType = (*json)["type"].asString();
      hasUpdates = true;
    }
  }

  if (newType.has_value() && *newType != "user" && *newType != "gym") {
    Json::Value err;
    err["error"] = "Invalid account type. Must be 'user' or 'gym'";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  if (json->isMember("new_password") && newPassword.empty()) {
    Json::Value err;
    err["error"] = "New password cannot be empty";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  const bool requirePwVerify = !newPassword.empty();
  auto auth = AuthenticateUser(req, json, callback, requirePwVerify);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;
  const std::string oldUsername = dbUser.getValueOfUsername();

  if (newUsername.empty() && json->isMember("username")) {
    const std::string requestedUser = (*json)["username"].asString();
    if (!requestedUser.empty() && requestedUser != oldUsername) {
      if (auth->isSessionAuth) {
        newUsername = requestedUser;
        hasUpdates = true;
      }
    }
  }

  if (!hasUpdates) {
    Json::Value err;
    err["error"] = "No update fields provided";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  if (!newUsername.empty() && newUsername != oldUsername) {
    try {
      auto existing = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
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
  }

  if (!newPassword.empty()) {
    dbUser.setPassword(newPassword);
  }

  if (newOrg.has_value()) {
    dbUser.setOrganization(*newOrg);
  }

  if (newType.has_value()) {
    dbUser.setAccountType(*newType);
  }

  try {
    mapper.update(dbUser);
    if (!newUsername.empty() && newUsername != oldUsername) {
      users.erase(oldUsername);
    }
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error updating account details: " << e.base().what();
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
    if (!newUsername.empty() && newUsername != oldUsername) {
      session->modify<std::string>(
          "username",
          [&](std::string &currentUsername) { currentUsername = newUsername; });
    }
    if (newType.has_value()) {
      session->modify<std::string>(
          "accountType",
          [&](std::string &currentType) { currentType = *newType; });
    }
  }

  User publicUser = {
      dbUser.getValueOfUsername(), "", dbUser.getValueOfOrganization(),
      dbUser.getValueOfAccountType() == "gym" ? AccountType::gym
                                              : AccountType::user};

  Json::Value resp = PublicUserJson(publicUser);
  resp["message"] = "Account successfully updated";
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

}
