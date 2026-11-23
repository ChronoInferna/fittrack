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

}