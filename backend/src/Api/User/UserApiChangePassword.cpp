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
void UserApi::changePassword(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  std::string newPassword;
  if (json->isMember("new_password")) {
    newPassword = (*json)["new_password"].asString();
  } else if (json->isMember("newPassword")) {
    newPassword = (*json)["newPassword"].asString();
  }

  if (newPassword.empty()) {
    Json::Value err;
    err["error"] = "New password cannot be empty";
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

  dbUser.setPassword(newPassword);
  try {
    mapper.update(dbUser);
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error updating password: " << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  Json::Value resp;
  resp["message"] = "Password successfully updated";
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

}