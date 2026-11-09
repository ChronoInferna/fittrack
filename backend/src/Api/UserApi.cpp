#include "UserApi.hpp"

#include <map>
#include <mutex>
#include <optional>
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
  User publicUser = {user.GetUsername(), "", user.GetOrganization(),
                     user.GetType()};

  return ToJson(publicUser);
}

static void InitUserSession(const HttpRequestPtr &req,
                            const drogon_model::fittrack::Users &user) {
  auto session = req->session();
  if (session) {
    session->clear();
    if (user.getId()) {
      session->insert("userId", user.getValueOfId());
    }
    session->insert("username", user.getValueOfUsername());
    session->insert("accountType", user.getValueOfAccountType());
    session->insert("authenticated", true);
  }
}

} // namespace

namespace api::v1 {

void UserApi::login(const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Check the required fields.
  User credentials = ReadJsonAsUser(*json);
  if (credentials.GetUsername().empty() || credentials.GetPassword().empty()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Return the user if it is valid
  std::optional<drogon_model::fittrack::Users> authenticatedUser;

  {
    std::lock_guard lock(usersMutex);

    auto dbClient = drogon::app().getDbClient();
    Mapper<drogon_model::fittrack::Users> mapper(dbClient);
    try {
      auto user = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, credentials.GetUsername()));
      if (user.getValueOfPassword() == credentials.GetPassword()) {
        authenticatedUser = user;
      }
    } catch (const UnexpectedRows &e) {
      LOG_ERROR << "User not found!";
    } catch (const DrogonDbException &e) {
      LOG_ERROR << "Database error during login: " << e.base().what();
    }
  }

  if (!authenticatedUser) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  // Initialize Drogon session for security
  InitUserSession(req, *authenticatedUser);

  User publicUser = {
      authenticatedUser->getValueOfUsername(), "",
      authenticatedUser->getValueOfOrganization(),
      authenticatedUser->getValueOfAccountType() == "gym" ? AccountType::gym
                                                          : AccountType::user};

  auto response = HttpResponse::newHttpJsonResponse(PublicUserJson(publicUser));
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

  // Check the required fields.
  User user = ReadJsonAsUser(*json);
  if (user.GetUsername().empty() || user.GetPassword().empty()) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Save the user if that username isn't already taken.
  bool alreadyExists = false;
  std::optional<drogon_model::fittrack::Users> createdUser;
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
      }
    } catch (const UnexpectedRows &e) {
      // User does not exist, proceeding to insert
      drogon_model::fittrack::Users newUser;
      newUser.setUsername(user.GetUsername());
      newUser.setPassword(user.GetPassword());
      newUser.setOrganization(user.GetOrganization());
      newUser.setAccountType(user.GetType() == AccountType::gym ? "gym"
                                                               : "user");
      try {
        mapper.insert(newUser);
        createdUser = newUser;
      } catch (const DrogonDbException &dbEx) {
        std::cout << "Failed to insert user: " << dbEx.base().what();
        LOG_ERROR << "Failed to insert user: " << dbEx.base().what();
      }
    } catch (const DrogonDbException &e) {
      std::cout << "Database error checking for existing user: "
                << e.base().what();
      LOG_ERROR << "Database error checking for existing user: "
                << e.base().what();
    }
  }

  // Tell the frontend what happened.
  if (alreadyExists) {
    SendStatus(req, callback, k409Conflict);
    return;
  }

  if (!createdUser) {
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  // Initialize Drogon session for security upon successful registration
  InitUserSession(req, *createdUser);

  auto response = HttpResponse::newHttpJsonResponse(PublicUserJson(user));
  SetCodeAndHeaders(response, req, callback, k201Created);
}

void UserApi::logout(
    const HttpRequestPtr &req,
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

void UserApi::getCurrentUser(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto session = req->session();
  if (!session) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  auto auth = session->getOptional<bool>("authenticated");
  if (!auth.has_value() || !*auth) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  auto usernameOpt = session->getOptional<std::string>("username");
  if (!usernameOpt.has_value() || usernameOpt->empty()) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);
  try {
    auto dbUser = mapper.findOne(
        Criteria(drogon_model::fittrack::Users::Cols::_username,
                 CompareOperator::EQ, *usernameOpt));
    User publicUser = {
        dbUser.getValueOfUsername(), "",
        dbUser.getValueOfOrganization(),
        dbUser.getValueOfAccountType() == "gym" ? AccountType::gym
                                                : AccountType::user};
    auto response = HttpResponse::newHttpJsonResponse(PublicUserJson(publicUser));
    SetCodeAndHeaders(response, req, callback, k200OK);
  } catch (const UnexpectedRows &) {
    SendStatus(req, callback, k404NotFound);
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error fetching current user: " << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
  }
}

void UserApi::deleteAccount(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {

  auto session = req->session();
  bool sessionAuth = false;
  std::string sessionUsername;

  if (session) {
    auto auth = session->getOptional<bool>("authenticated");
    auto userOpt = session->getOptional<std::string>("username");
    if (auth.has_value() && *auth && userOpt.has_value() && !userOpt->empty()) {
      sessionAuth = true;
      sessionUsername = *userOpt;
    }
  }

  auto json = ParseJson(req);

  // Case 1: Authenticated via Drogon session
  if (sessionAuth) {
    // If request body provides a username, it must match the session's username.
    if (json) {
      if (json->isMember("username")) {
        const std::string requestedUser = (*json)["username"].asString();
        if (!requestedUser.empty() && requestedUser != sessionUsername) {
          // Forbidden: cannot delete another user's account
          SendStatus(req, callback, k403Forbidden);
          return;
        }
      }
      // If request body provides a password, verify it
      if (json->isMember("password")) {
        const std::string requestedPassword = (*json)["password"].asString();
        if (!requestedPassword.empty()) {
          auto dbClient = drogon::app().getDbClient();
          Mapper<drogon_model::fittrack::Users> mapper(dbClient);
          try {
            auto dbUser = mapper.findOne(
                Criteria(drogon_model::fittrack::Users::Cols::_username,
                         CompareOperator::EQ, sessionUsername));
            if (dbUser.getValueOfPassword() != requestedPassword) {
              SendStatus(req, callback, k401Unauthorized);
              return;
            }
          } catch (const UnexpectedRows &) {
            SendStatus(req, callback, k404NotFound);
            return;
          } catch (const DrogonDbException &e) {
            LOG_ERROR << "Database error during password verification: "
                      << e.base().what();
            SendStatus(req, callback, k500InternalServerError);
            return;
          }
        }
      }
    }

    // Delete user from database
    std::lock_guard lock(usersMutex);
    auto dbClient = drogon::app().getDbClient();
    Mapper<drogon_model::fittrack::Users> mapper(dbClient);
    try {
      size_t count = mapper.deleteBy(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, sessionUsername));
      users.erase(sessionUsername);

      if (count == 0) {
        SendStatus(req, callback, k404NotFound);
        return;
      }
    } catch (const DrogonDbException &e) {
      LOG_ERROR << "Database error during account deletion: " << e.base().what();
      SendStatus(req, callback, k500InternalServerError);
      return;
    }

    // Clear session for security
    session->clear();

    Json::Value resp;
    resp["message"] = "Account successfully deleted";
    resp["username"] = sessionUsername;
    auto response = HttpResponse::newHttpJsonResponse(resp);
    SetCodeAndHeaders(response, req, callback, k200OK);
    return;
  }

  // Case 2: Not authenticated via session - require valid credentials in body
  if (!json) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  User credentials = ReadJsonAsUser(*json);
  if (credentials.GetUsername().empty() || credentials.GetPassword().empty()) {
    SendStatus(req, callback, k401Unauthorized);
    return;
  }

  {
    std::lock_guard lock(usersMutex);
    auto dbClient = drogon::app().getDbClient();
    Mapper<drogon_model::fittrack::Users> mapper(dbClient);
    try {
      auto dbUser = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, credentials.GetUsername()));
      if (dbUser.getValueOfPassword() != credentials.GetPassword()) {
        SendStatus(req, callback, k401Unauthorized);
        return;
      }
      mapper.deleteByPrimaryKey(dbUser.getValueOfId());
      users.erase(credentials.GetUsername());
    } catch (const UnexpectedRows &) {
      SendStatus(req, callback, k404NotFound);
      return;
    } catch (const DrogonDbException &e) {
      LOG_ERROR << "Database error during account deletion: " << e.base().what();
      SendStatus(req, callback, k500InternalServerError);
      return;
    }
  }

  if (session) {
    session->clear();
  }

  Json::Value resp;
  resp["message"] = "Account successfully deleted";
  resp["username"] = credentials.GetUsername();
  auto response = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(response, req, callback, k200OK);
}

} // namespace api::v1
