#include "UserApi.hpp"

#include <utility>

#include "../../../shared/src/Structs/User.h"
#include "../Util/JsonUtil.h"

namespace api::v1 {

void UserApi::getInfo(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback,
                      std::string username) const {

  // While the user type does store passwords, passwords should never be sent
  // out from the server.
  const User user = {std::move(username), "", "", AccountType::user};

  const auto json = ToJson(user);

  const auto response = HttpResponse::newHttpJsonResponse(json);
  response->addCorsHeaders(req);
  callback(response);
}

void UserApi::login(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) const {

  // While the user type does store passwords, passwords should never be sent
  // out from the server.
  const User user = {"test", "", "", AccountType::user};

  const auto json = ToJson(user);

  const auto response = HttpResponse::newHttpJsonResponse(json);
  response->addCorsHeaders(req);
  callback(response);
}

} // namespace api::v1
