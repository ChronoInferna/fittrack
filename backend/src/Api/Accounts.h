#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

// Account registration, login and account details.
// Routes are served under /api/v1/Accounts.
class Accounts : public HttpController<Accounts> {
public:
  METHOD_LIST_BEGIN
  METHOD_ADD(Accounts::registerAccount, "/register", Post);
  METHOD_ADD(Accounts::login, "/login", Post);
  METHOD_ADD(Accounts::getInfo, "/{id}", Get);
  METHOD_ADD(Accounts::updateInfo, "/{id}", Put);
  METHOD_LIST_END

  void registerAccount(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback) const;

  void login(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback) const;

  void getInfo(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      int accountId) const;

  void updateInfo(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      int accountId) const;
};

} // namespace api::v1
