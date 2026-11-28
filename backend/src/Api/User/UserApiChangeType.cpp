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

void UserApi::changeAccountType(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  std::string newType;
  if (json->isMember("account_type")) {
    if ((*json)["account_type"].isString()) {
      newType = (*json)["account_type"].asString();
    }
  } else if (json->isMember("type")) {
    if ((*json)["type"].isInt()) {
      newType = ((*json)["type"].asInt() == 1) ? "gym" : "user";
    } else if ((*json)["type"].isString()) {
      newType = (*json)["type"].asString();
    }
  }

  if (newType != "user" && newType != "gym") {
    Json::Value err;
    err["error"] = "Invalid account type. Must be 'user' or 'gym'";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  auto auth = AuthenticateUser(req, json, callback, false);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  dbUser.setAccountType(newType);
  try {
    mapper.update(dbUser);
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error updating account type: " << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  auto session = req->session();
  if (session && auth->isSessionAuth) {
    session->insert("accountType", newType);
  }

  Json::Value resp;
  resp["message"] = "Account type successfully updated";
  resp["account_type"] = newType;
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

}