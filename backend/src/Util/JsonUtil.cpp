#include "JsonUtil.h"

User ReadJsonAsUser(Json::Value json) {
  return {
    json["username"].as<std::string>(),
      json["password"].as<std::string>(),
      json["organization"].as<std::string>(),
      static_cast<AccountType>(json["type"].as<int>()),
  };
}

Json::Value ToJson(User user) {
  Json::Value json;
  json["username"] = user.GetUsername();
  json["password"] = user.GetPassword();
  json["organization"] = user.GetOrganization();
  json["type"] = static_cast<int>(user.GetType());
  return json;
}