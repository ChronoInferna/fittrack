#include "JsonUtil.h"

#include <spanstream>

/// Reads HTTP request data as a json object.
/// @param req The Input HTTP request
/// @returns An optional containing the json object if valid, or null if invalid.
std::optional<Json::Value> ParseJson(const drogon::HttpRequestPtr &req) {
  Json::CharReaderBuilder builder;
  Json::Value json;
  std::string errors;

  std::ispanstream stream(req->body());

  if (!Json::parseFromStream(builder, stream, &json, &errors)) {
    return std::nullopt;
  }

  if (!json.isObject()) {
    return std::nullopt;
  }

  return json;
}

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

Json::Value ToJson(const Equipment &equipment) {
  Json::Value json;
  json["type"] = static_cast<int>(equipment.GetType());
  json["amount"] = equipment.GetCount();
  return json;
}
