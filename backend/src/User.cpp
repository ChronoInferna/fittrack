#include "fittrack/backend/User.hpp"

namespace api::v1 {

void User::getInfo(const HttpRequestPtr &req,
                   std::function<void(const HttpResponsePtr &)> &&callback,
                   int userId) const {
  Json::Value json;
  json["id"] = userId;
  json["name"] = "John";

  auto response = HttpResponse::newHttpJsonResponse(json);
  callback(std::move(response));
}

} // namespace api::v1
