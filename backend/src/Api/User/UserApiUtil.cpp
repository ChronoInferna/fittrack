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

  Json::Value UserApi::PublicUserJson(const User &user) {
    User publicUser = {user.GetUsername(), "", user.GetOrganization(),
                       user.GetType()};

    return ToJson(publicUser);
  }

  void UserApi::InitUserSession(const HttpRequestPtr &req,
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

void UserApi::UpdateSessionValue(const drogon::SessionPtr &session,
                               const std::string &key,
                               const std::string &value) {
  if (session) {
    session->erase(key);
    session->insert(key, value);
  }
}

std::optional<UserApi::AuthContext> UserApi::AuthenticateUser(const HttpRequestPtr &req,
                 const std::optional<Json::Value> &json,
                 std::function<void(const HttpResponsePtr &)> &callback,
                 bool requirePasswordVerification) {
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
}