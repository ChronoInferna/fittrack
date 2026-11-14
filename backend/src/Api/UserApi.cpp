#include "UserApi.hpp"

#include <map>
#include <mutex>
#include <optional>
#include <print>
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

static void UpdateSessionValue(const drogon::SessionPtr &session,
                               const std::string &key,
                               const std::string &value) {
  if (session) {
    session->erase(key);
    session->insert(key, value);
  }
}

struct AuthContext {
  drogon_model::fittrack::Users user;
  bool isSessionAuth = false;
  std::string sessionUsername;
};

static std::optional<AuthContext>
AuthenticateUser(const HttpRequestPtr &req,
                 const std::optional<Json::Value> &json,
                 std::function<void(const HttpResponsePtr &)> &callback,
                 bool requirePasswordVerification = false) {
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

  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  if (sessionAuth) {
    if (json) {
      if (json->isMember("current_username")) {
        const std::string cur = (*json)["current_username"].asString();
        if (!cur.empty() && cur != sessionUsername) {
          Json::Value err;
          err["error"] = "Cannot modify another user's account";
          auto res = HttpResponse::newHttpJsonResponse(err);
          SetCodeAndHeaders(res, req, callback, k403Forbidden);
          return std::nullopt;
        }
      } else if (json->isMember("username") &&
                 (json->isMember("new_username") ||
                  json->isMember("newUsername"))) {
        const std::string cur = (*json)["username"].asString();
        if (!cur.empty() && cur != sessionUsername) {
          Json::Value err;
          err["error"] = "Cannot modify another user's account";
          auto res = HttpResponse::newHttpJsonResponse(err);
          SetCodeAndHeaders(res, req, callback, k403Forbidden);
          return std::nullopt;
        }
      }
    }

    drogon_model::fittrack::Users dbUser;
    try {
      dbUser = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, sessionUsername));
    } catch (const UnexpectedRows &) {
      SendStatus(req, callback, k404NotFound);
      return std::nullopt;
    } catch (const DrogonDbException &e) {
      LOG_ERROR << "Database error fetching session user: " << e.base().what();
      SendStatus(req, callback, k500InternalServerError);
      return std::nullopt;
    }

    std::string providedPassword;
    if (json) {
      if (json->isMember("current_password")) {
        providedPassword = (*json)["current_password"].asString();
      } else if (json->isMember("old_password")) {
        providedPassword = (*json)["old_password"].asString();
      } else if (json->isMember("password") &&
                 (json->isMember("new_password") ||
                  json->isMember("newPassword"))) {
        providedPassword = (*json)["password"].asString();
      }
    }

    if (requirePasswordVerification && providedPassword.empty()) {
      Json::Value err;
      err["error"] = "Current password is required";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k401Unauthorized);
      return std::nullopt;
    }

    if (!providedPassword.empty() &&
        providedPassword != dbUser.getValueOfPassword()) {
      Json::Value err;
      err["error"] = "Current password is incorrect";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k401Unauthorized);
      return std::nullopt;
    }

    return AuthContext{dbUser, true, sessionUsername};
  }

  // Not session authenticated
  if (!json) {
    SendStatus(req, callback, k401Unauthorized);
    return std::nullopt;
  }

  std::string username;
  if (json->isMember("current_username")) {
    username = (*json)["current_username"].asString();
  } else if (json->isMember("username")) {
    username = (*json)["username"].asString();
  }

  std::string password;
  if (json->isMember("current_password")) {
    password = (*json)["current_password"].asString();
  } else if (json->isMember("old_password")) {
    password = (*json)["old_password"].asString();
  } else if (json->isMember("password")) {
    password = (*json)["password"].asString();
  }

  if (username.empty() || password.empty()) {
    Json::Value err;
    err["error"] = "Username and password required for authentication";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k401Unauthorized);
    return std::nullopt;
  }

  drogon_model::fittrack::Users dbUser;
  try {
    dbUser =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, username));
  } catch (const UnexpectedRows &) {
    SendStatus(req, callback, k404NotFound);
    return std::nullopt;
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error fetching user: " << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return std::nullopt;
  }

  if (dbUser.getValueOfPassword() != password) {
    SendStatus(req, callback, k401Unauthorized);
    return std::nullopt;
  }

  return AuthContext{dbUser, false, username};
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

  User publicUser = {authenticatedUser->getValueOfUsername(), "",
                     authenticatedUser->getValueOfOrganization(),
                     authenticatedUser->getValueOfAccountType() == "gym"
                         ? AccountType::gym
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
    std::println("getCurrentUser: session username = {}", *usernameOpt);
    std::println("Looking up username: {}", *usernameOpt);

    auto count =
        mapper.count(Criteria(drogon_model::fittrack::Users::Cols::_username,
                              CompareOperator::EQ, *usernameOpt));

    std::println("Matching database rows: {}", count);
    auto dbUser =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, *usernameOpt));
    User publicUser = {
        dbUser.getValueOfUsername(), "", dbUser.getValueOfOrganization(),
        dbUser.getValueOfAccountType() == "gym" ? AccountType::gym
                                                : AccountType::user};
    auto response =
        HttpResponse::newHttpJsonResponse(PublicUserJson(publicUser));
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
    // If request body provides a username, it must match the session's
    // username.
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
      LOG_ERROR << "Database error during account deletion: "
                << e.base().what();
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
      LOG_ERROR << "Database error during account deletion: "
                << e.base().what();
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

void UserApi::changeUsername(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  auto auth = AuthenticateUser(req, json, callback, false);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;
  const std::string oldUsername = dbUser.getValueOfUsername();

  std::string newUsername;
  if (json->isMember("new_username")) {
    newUsername = (*json)["new_username"].asString();
  } else if (json->isMember("newUsername")) {
    newUsername = (*json)["newUsername"].asString();
  } else if (json->isMember("username") && auth->isSessionAuth) {
    newUsername = (*json)["username"].asString();
  }

  if (newUsername.empty()) {
    Json::Value err;
    err["error"] = "New username cannot be empty";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  if (oldUsername == newUsername) {
    Json::Value resp;
    resp["message"] = "Username unchanged";
    resp["username"] = newUsername;
    auto res = HttpResponse::newHttpJsonResponse(resp);
    SetCodeAndHeaders(res, req, callback, k200OK);
    return;
  }

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  try {
    auto existing =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, newUsername));
    if (existing.getId()) {
      Json::Value err;
      err["error"] = "Username already taken";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k409Conflict);
      return;
    }
  } catch (const UnexpectedRows &) {
    // Available
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error checking username availability: "
              << e.base().what();
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  dbUser.setUsername(newUsername);
  try {
    size_t count = mapper.update(dbUser);
    auto updatedUser =
        mapper.findOne(Criteria(drogon_model::fittrack::Users::Cols::_username,
                                CompareOperator::EQ, newUsername));

    std::println("Updated DB username: {}", updatedUser.getValueOfUsername());
    std::println("mapper.update affected rows: {}", count);
    users.erase(oldUsername);
  } catch (const DrogonDbException &e) {
    std::println("mapper.update threw DrogonDbException: {}", e.base().what());
    LOG_ERROR << "Database error updating username: " << e.base().what();
    std::string errStr = e.base().what();
    if (errStr.find("unique") != std::string::npos ||
        errStr.find("duplicate") != std::string::npos) {
      Json::Value err;
      err["error"] = "Username already taken";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k409Conflict);
      return;
    }
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  auto session = req->session();
  if (session && auth->isSessionAuth) {
    session->modify<std::string>("username", [&](std::string &currentUsername) {
      currentUsername = newUsername;
    });
  }

  Json::Value resp;
  resp["message"] = "Username successfully updated";
  resp["username"] = newUsername;
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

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

  auto auth = AuthenticateUser(req, json, callback, true);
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

void UserApi::updateAccount(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  bool hasUpdates = false;
  std::string newUsername;
  if (json->isMember("new_username")) {
    newUsername = (*json)["new_username"].asString();
    hasUpdates = true;
  } else if (json->isMember("newUsername")) {
    newUsername = (*json)["newUsername"].asString();
    hasUpdates = true;
  }

  std::string newPassword;
  if (json->isMember("new_password")) {
    newPassword = (*json)["new_password"].asString();
    hasUpdates = true;
  } else if (json->isMember("newPassword")) {
    newPassword = (*json)["newPassword"].asString();
    hasUpdates = true;
  }

  std::optional<std::string> newOrg;
  if (json->isMember("organization")) {
    newOrg = (*json)["organization"].asString();
    hasUpdates = true;
  }

  std::optional<std::string> newType;
  if (json->isMember("account_type")) {
    if ((*json)["account_type"].isString()) {
      newType = (*json)["account_type"].asString();
      hasUpdates = true;
    }
  } else if (json->isMember("type")) {
    if ((*json)["type"].isInt()) {
      newType = ((*json)["type"].asInt() == 1) ? "gym" : "user";
      hasUpdates = true;
    } else if ((*json)["type"].isString()) {
      newType = (*json)["type"].asString();
      hasUpdates = true;
    }
  }

  if (newType.has_value() && *newType != "user" && *newType != "gym") {
    Json::Value err;
    err["error"] = "Invalid account type. Must be 'user' or 'gym'";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  if (json->isMember("new_password") && newPassword.empty()) {
    Json::Value err;
    err["error"] = "New password cannot be empty";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  const bool requirePwVerify = !newPassword.empty();
  auto auth = AuthenticateUser(req, json, callback, requirePwVerify);
  if (!auth) {
    return;
  }

  auto dbUser = auth->user;
  const std::string oldUsername = dbUser.getValueOfUsername();

  if (newUsername.empty() && json->isMember("username")) {
    const std::string requestedUser = (*json)["username"].asString();
    if (!requestedUser.empty() && requestedUser != oldUsername) {
      if (auth->isSessionAuth) {
        newUsername = requestedUser;
        hasUpdates = true;
      }
    }
  }

  if (!hasUpdates) {
    Json::Value err;
    err["error"] = "No update fields provided";
    auto res = HttpResponse::newHttpJsonResponse(err);
    SetCodeAndHeaders(res, req, callback, k400BadRequest);
    return;
  }

  std::lock_guard lock(usersMutex);
  auto dbClient = drogon::app().getDbClient();
  Mapper<drogon_model::fittrack::Users> mapper(dbClient);

  if (!newUsername.empty() && newUsername != oldUsername) {
    try {
      auto existing = mapper.findOne(
          Criteria(drogon_model::fittrack::Users::Cols::_username,
                   CompareOperator::EQ, newUsername));
      if (existing.getId()) {
        Json::Value err;
        err["error"] = "Username already taken";
        auto res = HttpResponse::newHttpJsonResponse(err);
        SetCodeAndHeaders(res, req, callback, k409Conflict);
        return;
      }
    } catch (const UnexpectedRows &) {
      // Available
    } catch (const DrogonDbException &e) {
      LOG_ERROR << "Database error checking username availability: "
                << e.base().what();
      SendStatus(req, callback, k500InternalServerError);
      return;
    }
    dbUser.setUsername(newUsername);
  }

  if (!newPassword.empty()) {
    dbUser.setPassword(newPassword);
  }

  if (newOrg.has_value()) {
    dbUser.setOrganization(*newOrg);
  }

  if (newType.has_value()) {
    dbUser.setAccountType(*newType);
  }

  try {
    mapper.update(dbUser);
    if (!newUsername.empty() && newUsername != oldUsername) {
      users.erase(oldUsername);
    }
  } catch (const DrogonDbException &e) {
    LOG_ERROR << "Database error updating account details: " << e.base().what();
    std::string errStr = e.base().what();
    if (errStr.find("unique") != std::string::npos ||
        errStr.find("duplicate") != std::string::npos) {
      Json::Value err;
      err["error"] = "Username already taken";
      auto res = HttpResponse::newHttpJsonResponse(err);
      SetCodeAndHeaders(res, req, callback, k409Conflict);
      return;
    }
    SendStatus(req, callback, k500InternalServerError);
    return;
  }

  auto session = req->session();
  if (session && auth->isSessionAuth) {
    if (!newUsername.empty() && newUsername != oldUsername) {
      session->modify<std::string>(
          "username",
          [&](std::string &currentUsername) { currentUsername = newUsername; });
    }
    if (newType.has_value()) {
      session->modify<std::string>(
          "accountType",
          [&](std::string &currentType) { currentType = *newType; });
    }
  }

  User publicUser = {
      dbUser.getValueOfUsername(), "", dbUser.getValueOfOrganization(),
      dbUser.getValueOfAccountType() == "gym" ? AccountType::gym
                                              : AccountType::user};

  Json::Value resp = PublicUserJson(publicUser);
  resp["message"] = "Account successfully updated";
  auto res = HttpResponse::newHttpJsonResponse(resp);
  SetCodeAndHeaders(res, req, callback, k200OK);
}

} // namespace api::v1
