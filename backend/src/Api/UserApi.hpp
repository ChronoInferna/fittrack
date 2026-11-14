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

  METHOD_ADD(UserApi::updateAccount, "/update", Put, Post, Patch);
  METHOD_ADD(UserApi::updateAccount, "/auth/update", Put, Post, Patch);
  METHOD_ADD(UserApi::updateAccount, "/profile", Put, Post, Patch);
  METHOD_ADD(UserApi::updateAccount, "/auth/profile", Put, Post, Patch);
  METHOD_ADD(UserApi::updateAccount, "/account", Put, Post, Patch);
  METHOD_ADD(UserApi::updateAccount, "/auth/account", Put, Post, Patch);

  METHOD_ADD(UserApi::changeUsername, "/change-username", Put, Post, Patch);
  METHOD_ADD(UserApi::changeUsername, "/auth/change-username", Put, Post, Patch);
  METHOD_ADD(UserApi::changeUsername, "/username", Put, Post, Patch);
  METHOD_ADD(UserApi::changeUsername, "/auth/username", Put, Post, Patch);
  METHOD_ADD(UserApi::changeUsername, "/account/username", Put, Post, Patch);

  METHOD_ADD(UserApi::changePassword, "/change-password", Put, Post, Patch);
  METHOD_ADD(UserApi::changePassword, "/auth/change-password", Put, Post, Patch);
  METHOD_ADD(UserApi::changePassword, "/password", Put, Post, Patch);
  METHOD_ADD(UserApi::changePassword, "/auth/password", Put, Post, Patch);
  METHOD_ADD(UserApi::changePassword, "/account/password", Put, Post, Patch);

  METHOD_ADD(UserApi::changeOrganization, "/organization", Put, Post, Patch);
  METHOD_ADD(UserApi::changeOrganization, "/auth/organization", Put, Post, Patch);
  METHOD_ADD(UserApi::changeOrganization, "/account/organization", Put, Post, Patch);

  METHOD_ADD(UserApi::changeAccountType, "/account-type", Put, Post, Patch);
  METHOD_ADD(UserApi::changeAccountType, "/auth/account-type", Put, Post, Patch);
  METHOD_ADD(UserApi::changeAccountType, "/account/type", Put, Post, Patch);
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
  void updateAccount(const HttpRequestPtr &req,
                     std::function<void(const HttpResponsePtr &)> &&callback);
  void changeUsername(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback);
  void changePassword(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback);
  void changeOrganization(const HttpRequestPtr &req,
                          std::function<void(const HttpResponsePtr &)> &&callback);
  void changeAccountType(const HttpRequestPtr &req,
                         std::function<void(const HttpResponsePtr &)> &&callback);

public:
  UserApi() { LOG_DEBUG << "User constructor!"; }

private:
  std::map<std::string, User> users;
  std::mutex usersMutex;
};

} // namespace api::v1
