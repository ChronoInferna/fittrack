#ifndef FITTRACK_JSONUTIL_H
#define FITTRACK_JSONUTIL_H

#include <drogon/drogon.h>

#include "../../../shared/src/Structs/Equipment.h"
#include "../../../shared/src/Structs/User.h"

std::optional<Json::Value> ParseJson(const drogon::HttpRequestPtr &req);

User ReadJsonAsUser(Json::Value json);

Json::Value ToJson(User user);

Json::Value ToJson(const Equipment &equipment);

#endif // FITTRACK_JSONUTIL_H
