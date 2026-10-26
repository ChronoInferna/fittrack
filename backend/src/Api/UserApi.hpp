#pragma once

#include <drogon/HttpController.h>
#include "../../../shared/src/Structs/User.h"

using namespace drogon;

namespace api::v1 {

class UserApi : public HttpController<UserApi> {

public:
  METHOD_LIST_BEGIN
  METHOD_ADD(UserApi::getInfo, "/{1}", Get);
  METHOD_ADD(UserApi::login, "/login", Post); // Test endpoint - need {1} later
  METHOD_ADD(UserApi::registerUser, "/register", Post); // NEW
  METHOD_LIST_END

  void getInfo(const HttpRequestPtr &req,
               std::function<void(const HttpResponsePtr &)> &&callback,
               std::string username);
  void login(const HttpRequestPtr &req,
             std::function<void(const HttpResponsePtr &)> &&callback);
  void registerUser(const HttpRequestPtr &req,
              std::function<void(const HttpResponsePtr &)> &&callback);

public:
  UserApi() { LOG_DEBUG << "User constructor!"; }

private:
  std::map<std::string, User> users;
  std::mutex usersMutex;
};

} // namespace api::v1
