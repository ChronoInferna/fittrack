#ifndef FITTRACK_JSONUTIL_H
#define FITTRACK_JSONUTIL_H

#include <drogon/drogon.h>

#include "../../../shared/src/Structs/User.h"

User ReadJsonAsUser(Json::Value json);

Json::Value ToJson(User user);

#endif // FITTRACK_JSONUTIL_H
