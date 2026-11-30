
#include "EquipmentModule.h"

#include <QNetworkReply>
#include <QUrl>
#include <utility>

#include "../Util/HttpUtil.h"
#include "../Util/JsonUtil.h"

#include "../App.h"

EquipmentModule::EquipmentModule() {
  _equipmentData = std::map<EquipmentType, Equipment>();
}

void EquipmentModule::LoadEquipmentData(const User& user) {
  _equipmentData.clear(); //Remove the old data in case we get a bad response.

  auto url = GetHost();
  url.setPath(("/api/v1/EquipmentApi/" + user.GetUsername()).c_str());
  const QNetworkRequest request(url);

  const auto jsonDoc = QJsonDocument(ToJson(_equipmentData));

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->get(
      request, jsonDoc.toJson());

  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    const auto code =
      reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (code == 200) { // Successful

      //TODO error reporting
        const auto returnedData = reply->readAll();
        const auto returnedJson = QJsonDocument::fromJson(returnedData);

        const auto jsonObject = returnedJson.object();

        auto equipmentData = ReadJsonAsEquipmentMap(jsonObject);

        App::Get()->moduleController()->equipmentModule()->SetEquipmentDataMap(equipmentData);
    }
  reply->deleteLater();
  });
}

void EquipmentModule::SetEquipmentDataMap(std::map<EquipmentType, Equipment> map) {
  _equipmentData = std::move(map);
}

void EquipmentModule::SendEquipmentData() const {
  const User user = App::Get()->moduleController()->accountModule()->GetCurrentUser().value();

  auto url = GetHost();
  url.setPath(("/api/v1/EquipmentApi/" + user.GetUsername()).c_str());
  const QNetworkRequest request(url);

  const auto jsonDoc = QJsonDocument(ToJson(_equipmentData));

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->post(
      request, jsonDoc.toJson());

  //TODO error reporting
  /*
  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    const auto code =
      reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (code == 200) { // Successful

    }
  reply->deleteLater();
  });
  */
}

void EquipmentModule::SetEquipmentData(Equipment data) {
  const auto t = data.GetType();

  _equipmentData.insert_or_assign(t, data);

  SendEquipmentData();
}

void EquipmentModule::EraseEquipmentData(EquipmentType type) {
  _equipmentData.erase(type);

  SendEquipmentData();
}

void EquipmentModule::EraseAllData() {
  _equipmentData.clear();
}