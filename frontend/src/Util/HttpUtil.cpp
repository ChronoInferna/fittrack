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
  //https://forum.qt.io/topic/121720/get-url-local-ip-in-qt-wasm/3
  const emscripten::val location = emscripten::val::global("location");
  const auto host = QString::fromStdString(location["hostname"].as<std::string>());
  const int port = stoi(location["port"].as<std::string>());

  auto url = QUrl();
  url.setHost(host);
  url.setPort(port);
  return url;
}