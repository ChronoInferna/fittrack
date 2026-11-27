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
  //Currently relies on hardcoded host. This could probably be changed...
  const auto host = QString::fromStdString("127.0.0.1");
  const auto port = 8080;

  auto url = QUrl();
  url.setHost(host);
  url.setPort(port);
  return url;
}