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

void UserApi::changeOrganization(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  if (!json->isMember("organization")) {
    Json::Value err;
    err["error"] = "Organization field is required";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  const std::string newOrg = (*json)["organization"].asString();

  auto auth = AuthenticateUser(req, json, callback, false);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  dbUser.setOrganization(newOrg);
  try {
    mapper.update(dbUser);
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error updating organization: " << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  Json::Value resp;
  resp["message"] = "Organization successfully updated";
  resp["organization"] = newOrg;
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

} // namespace api::v1
