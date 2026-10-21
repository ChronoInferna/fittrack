#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

class UserApi : public HttpController<UserApi> {
public:
  METHOD_LIST_BEGIN
  METHOD_ADD(UserApi::getInfo, "/{1}", Get);
  METHOD_LIST_END

  void getInfo(const HttpRequestPtr &req,
               std::function<void(const HttpResponsePtr &)> &&callback,
               std::string username) const;

public:
  UserApi() { LOG_DEBUG << "User constructor!"; }
};

} // namespace api::v1
