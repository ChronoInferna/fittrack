#ifndef FITTRACK_JSONUTIL_H
#define FITTRACK_JSONUTIL_H

#include <QJsonObject>

#include "../../../shared/src/Structs/User.h"

User ReadJsonAsUser(QJsonObject json);

QJsonObject ToJson(User user);

#endif // FITTRACK_JSONUTIL_H
