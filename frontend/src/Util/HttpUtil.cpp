#include "HttpUtil.h"

#include <emscripten/val.h>

#include <QUrl>
#include <QJsonValue>

QUrl GetHost() {
  //https://forum.qt.io/topic/121720/get-url-local-ip-in-qt-wasm/3
  const emscripten::val location = emscripten::val::global("location");
  const auto host = QString::fromStdString(location["hostname"].as<std::string>());
  const auto proto = QString::fromStdString(location["protocol"].as<std::string>()).remove(':');
  const auto portStr = location["port"].as<std::string>();

  auto url = QUrl();
  url.setScheme(proto.isEmpty() ? QStringLiteral("https") : proto);
  url.setHost(host);
  if (!portStr.empty()) {
    url.setPort(std::stoi(portStr));
  }
  return url;
}
