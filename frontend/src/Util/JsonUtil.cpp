#include "JsonUtil.h"

#include <QJsonValue>
#include <QJsonArray>
#include <utility>

User ReadJsonAsUser(QJsonObject json) {
  return {
    json["username"].toString().toStdString(),
      json["password"].toString().toStdString(),
      json["organization"].toString().toStdString(),
      static_cast<AccountType>(json["type"].toInt())
  };
}

QJsonObject ToJson(const User& user) {
  QJsonObject json;
  json["username"] = QString(user.GetUsername().c_str());
  json["password"] = QString(user.GetPassword().c_str());
  json["organization"] = QString(user.GetOrganization().c_str());
  json["type"] = static_cast<int>(user.GetType());
  return json;
}

Equipment ReadJsonAsEquipment(QJsonObject json) {
  return {
    static_cast<EquipmentType>(json["type"].toInt()),
    json["amount"].toInt()
  };
}

QJsonObject ToJson(Equipment equipment) {
  QJsonObject json;
  json["type"] = static_cast<int>(equipment.GetType());
  json["amount"] = equipment.GetCount();
  return json;
}

std::vector<Equipment> ReadJsonAsEquipmentArray(QJsonObject json) {
  QJsonArray array = json["equipment"].toArray();
  std::vector<Equipment> res;

  for (const auto val : array) {
    res.push_back(ReadJsonAsEquipment(val.toObject()));
  }

  return res;
}

QJsonObject ToJson(const std::vector<Equipment>& equipment) {
  QJsonObject json;
  QJsonArray equipArray;

  for (const auto e : equipment) {
    equipArray.append(ToJson(e));
  }

  json["equipment"] = equipArray;
  return json;
}

std::map<EquipmentType, Equipment> ReadJsonAsEquipmentMap(QJsonObject json) {
  const std::vector<Equipment> toProcess = ReadJsonAsEquipmentArray(std::move(json));
  std::map<EquipmentType, Equipment> res;

  for (const auto val : toProcess) {
    res.insert({val.GetType(), val});
  }

  return res;
}

QJsonObject ToJson(const std::map<EquipmentType, Equipment>& equipment) {
  std::vector<Equipment> toProcess;

  for (const auto val : equipment | std::views::values) {
    toProcess.push_back(val);
  }

  return ToJson(toProcess);
}