#include "UserApi.hpp"

#include <map>
#include <mutex>
#include <spanstream>
#include <string>
#include <utility>

#include "../../../shared/src/Structs/User.h"
#include "../Util/HttpUtils.h"
#include "../Util/JsonUtil.h"
#include "../models/Users.h"

using namespace drogon::orm;

namespace {

static std::optional<Json::Value> ParseJson(const HttpRequestPtr &req) {

  Json::CharReaderBuilder builder;
  Json::Value json;
  std::string errors;

  std::ispanstream stream(req->body());

  if (!Json::parseFromStream(builder, stream, &json, &errors)) {
    return std::nullopt;
  }

  if (!json.isObject()) {
    return std::nullopt;
  }

  return json;
}

static Json::Value PublicUserJson(const User &user) {
  User publicUser = {user.GetUsername(), "", "", AccountType::user};

  return ToJson(publicUser);
}

} // namespace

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

void UserApi::login(const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // check the required fields.
  User credentials = ReadJsonAsUser(*json);
  if (credentials.GetUsername().empty() || credentials.GetPassword().empty()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Return the user if it is valid
  std::optional<User> authenticatedUser;

  {
    std::lock_guard lock(usersMutex);

    auto dbClient = drogon::app().getDbClient();
    Mapper<drogon_model::fittrack::Users> mapper(dbClient);
    try {
      auto user = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, credentials.GetUsername()));
      if (user.getValueOfPassword() == credentials.GetPassword()) {
        authenticatedUser = {user.getValueOfUsername(), "", "",
                             AccountType::user};
      }
    } catch (const UnexpectedRows &e) {
      LOG_ERROR << "User not found!";
    }
  }

  if (!authenticatedUser) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  auto response =
      HttpResponse::newHttpJsonResponse(PublicUserJson(*authenticatedUser));
  SetCodeAndHeaders(response, req, callback, k200OK);
}

void UserApi::registerUser(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // check the required fields.
  User user = ReadJsonAsUser(*json);
  if (user.GetUsername().empty() || user.GetPassword().empty()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Save the user if that username isnt already taken.
  bool alreadyExists = false;
  {
    std::lock_guard<std::mutex> lock(usersMutex);

    auto dbClient = drogon::app().getDbClient();
    Mapper<drogon_model::fittrack::Users> mapper(dbClient);
    try {
      auto existingUser = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, user.GetUsername()));
      if (existingUser.getId()) {
        alreadyExists = true;
      } else {
        drogon_model::fittrack::Users newUser;
        newUser.setUsername(user.GetUsername());
        newUser.setPassword(user.GetPassword());
        newUser.setOrganization(user.GetOrganization());
        newUser.setAccountType("user");
        mapper.insert(newUser);
      }
    } catch (const UnexpectedRows &e) {
      LOG_ERROR << "Error checking for existing user";
    }
  }

  // Tell the frontend what happened.
  if (alreadyExists) {
    SendStatus(req, callback, k409Conflict);
    return;
  }

  auto response = HttpResponse::newHttpJsonResponse(PublicUserJson(user));
  SetCodeAndHeaders(response, req, callback, k201Created);
}

} // namespace api::v1
