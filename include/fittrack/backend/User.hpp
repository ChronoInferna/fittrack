#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

class User : public HttpController<User> {
public:
  METHOD_LIST_BEGIN
  METHOD_ADD(User::getInfo, "/{id}", Get);
  METHOD_LIST_END

  void getInfo(const HttpRequestPtr &req,
               std::function<void(const HttpResponsePtr &)> &&callback,
               int userId) const;

public:
  User() { LOG_DEBUG << "User constructor!"; }
};

} // namespace api::v1
