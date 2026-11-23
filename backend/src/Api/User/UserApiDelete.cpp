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

}