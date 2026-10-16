

#include "HttpUtil.h"

#include <utility>

#include <QUrl>
#include <QJsonObject>
#include <QJsonValue>
#include <QNetworkRequest>
#include <QVariant>

#include <emscripten/val.h>

QJsonObject MapToJson(std::map<QString, QString> in) {
  auto result = QJsonObject();

  for (const auto &[k, v] : in) {
    result[k] = v;
  }

  return result;
}

QUrl GetHost() {

  //TODO reimplement this once the server can properly host the page
  //const emscripten::val location = emscripten::val::global("location");
  //const auto host = QString::fromStdString(location["host"].as<std::string>());
  //const auto port = stoi(location["port"].as<std::string>());
  const auto host = QString::fromStdString("127.0.0.1");
  const auto port = 8080;

  auto url = QUrl();
  url.setHost(host);
  url.setPort(port);
  return url;
}