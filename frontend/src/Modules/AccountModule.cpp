//
// Created by dougl on 10/15/2026.
//

#include "AccountModule.h"

#include <cstdio>

#include <QUrl>
#include <QVariant>
#include <QNetworkReply>
#include <QDebug>

#include <emscripten.h>

#include "../Util/HttpUtil.h"
#include "../Util/JS.h"

AccountModule::AccountModule(QNetworkAccessManager* qnam) {
  this->qnam = qnam;
}

void AccountModule::HttpTest() {
  //https://stackoverflow.com/questions/60107604/how-to-send-a-post-request-in-qt-with-the-json-body
  const auto url = GetHost();
  const QNetworkRequest request(url);

  QNetworkReply* reply = this->qnam->get(request);

  //qDebug() << "attempting to connect to server...";

  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    if(reply->error() == QNetworkReply::NoError){
      QString contents = QString::fromUtf8(reply->readAll());

      //qDebug() << contents;
    } else{
      QString err = reply->errorString();

      //qDebug() << err;
    }
    reply->deleteLater();
  });
}