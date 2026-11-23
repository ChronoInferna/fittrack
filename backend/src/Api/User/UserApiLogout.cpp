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

void UserApi::logout(const HttpRequestPtr &req,
                     std::function<void(const HttpResponsePtr &)> &&callback) {
  auto session = req->session();
  if (session) {
    session->clear();
  }

  Json::Value resp;
  resp["message"] = "Logged out successfully";
  auto response = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(response, req, callback, k200OK);
}

}