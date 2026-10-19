#include "JsonUtil.h"

#include <QJsonValue>


User ReadJsonAsUser(QJsonObject json) {
  return {
    json["username"].toString().toStdString(),
      json["password"].toString().toStdString(),
      json["organization"].toString().toStdString(),
      static_cast<AccountType>(json["type"].toInt())
  };
}

QJsonObject ToJson(User user) {
  QJsonObject json;
  json["username"] = QString(user.GetUsername().c_str());
  json["password"] = QString(user.GetPassword().c_str());
  json["organization"] = QString(user.GetOrganization().c_str());
  json["type"] = static_cast<int>(user.GetType());
  return json;
}