#include "UserApi.hpp"

#include <utility>
#include <map>
#include <mutex>
#include <sstream>
#include <string>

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

std::map<std::string, User> users;
std::mutex usersMutex;

// Sends an empty response with the given status code back to the frontend.
void SendStatus(const HttpRequestPtr &req,
                std::function<void(const HttpResponsePtr &)> &callback,
                HttpStatusCode code) {
  HttpResponsePtr response = HttpResponse::newHttpResponse();
  response->setStatusCode(code);
  response->addCorsHeaders(req);
  callback(response);
}

void UserApi::registerUser(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) const {

  //Turn the plain text into JSON.
  std::string bodyText(req->body());
  std::istringstream bodyStream(bodyText);
  Json::Value json;
  try {
    bodyStream >> json;
  } catch (...) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }
  if (!json.isObject()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  //check the required fields.
  User user = ReadJsonAsUser(json);
  if (user.GetUsername() == "" || user.GetPassword() == "") {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  //Save the user if that username isnt already taken.
  usersMutex.lock();
  bool alreadyExists = users.count(user.GetUsername()) > 0;
  if (!alreadyExists) {
    users.emplace(user.GetUsername(), user);
  }
  usersMutex.unlock();

  //Tell the frontend what happened.
  if (alreadyExists) {
    SendStatus(req, callback, k409Conflict);
  } else {
    SendStatus(req, callback, k201Created);
  }
}

} // namespace api::v1
