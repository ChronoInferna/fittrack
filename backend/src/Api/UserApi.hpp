#pragma once

#include "../../../shared/src/Structs/User.h"
#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

class UserApi : public HttpController<UserApi> {

public:
  METHOD_LIST_BEGIN
  METHOD_ADD(UserApi::login, "/auth/login", Post);
  METHOD_ADD(UserApi::login, "/login", Post);
  METHOD_ADD(UserApi::registerUser, "/register", Post);
  METHOD_ADD(UserApi::logout, "/auth/logout", Post, Get);
  METHOD_ADD(UserApi::logout, "/logout", Post, Get);
  METHOD_ADD(UserApi::getCurrentUser, "/auth/me", Get);
  METHOD_ADD(UserApi::getCurrentUser, "/me", Get);
  METHOD_ADD(UserApi::deleteAccount, "/delete", Delete, Post);
  METHOD_ADD(UserApi::deleteAccount, "/auth/delete", Delete, Post);
  METHOD_ADD(UserApi::deleteAccount, "", Delete);
  METHOD_LIST_END

  void login(const HttpRequestPtr &req,
             std::function<void(const HttpResponsePtr &)> &&callback);
  void registerUser(const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback);
  void logout(const HttpRequestPtr &req,
              std::function<void(const HttpResponsePtr &)> &&callback);
  void getCurrentUser(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback);
  void deleteAccount(const HttpRequestPtr &req,
                     std::function<void(const HttpResponsePtr &)> &&callback);

public:
  UserApi() { LOG_DEBUG << "User constructor!"; }

private:
  std::map<std::string, User> users;
  std::mutex usersMutex;
};

} // namespace api::v1
