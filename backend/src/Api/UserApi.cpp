#include "UserApi.hpp"

#include <utility>
#include <map>
#include <mutex>
#include <sstream>
#include <string>

#include "../../../shared/src/Structs/User.h"
#include "../Util/JsonUtil.h"
#include "../Util/HttpUtils.h"

namespace api::v1 {

void UserApi::getInfo(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback,
                      std::string username) {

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
    std::function<void(const HttpResponsePtr &)> &&callback) {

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
  if (user.GetUsername().empty() || user.GetPassword().empty()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  //Return the user if it is valid
  usersMutex.lock();
  bool success = users.contains(user.GetUsername()) && users[user.GetUsername()].GetPassword() == user.GetPassword();
  Json::Value retJson;

  if (success) {
    retJson = ToJson(users[user.GetUsername()]);
  }
  usersMutex.unlock();

  //Tell the frontend what happened.
  if (!success) {
    SendStatus(req, callback, k404NotFound);
  } else {
    const auto response = HttpResponse::newHttpJsonResponse(retJson);
    SetCodeAndHeaders(response, req, callback, k200OK);
  }
}

void UserApi::registerUser(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {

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
  if (user.GetUsername().empty() || user.GetPassword().empty()) {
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
