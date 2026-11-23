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

}