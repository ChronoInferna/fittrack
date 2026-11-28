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
    //std::println("getCurrentUser: session username = {}", *usernameOpt);
    //std::println("Looking up username: {}", *usernameOpt);

    auto count =
        mapper.count(Criteria(drogon_model::fittrack::Users::Cols::_username,
                              CompareOperator::EQ, *usernameOpt));

    //std::println("Matching database rows: {}", count);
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

}
