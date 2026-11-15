#include "ResourceModule.h"

#include <QNetworkReply>
#include <QUrl>

#include "../Util/HttpUtil.h"

#include "../App.h"

void ResourceModule::LoadResources() {
  LoadLogoSvg();
}

void ResourceModule::LoadLogoSvg() {
  auto url = GetHost();
  url.setPath("/fittrack_logo.svg");
  const QNetworkRequest request(url);

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->get(
      request);

  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    const auto code =
      reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (code == 200) { // Successful
      //Get the svg data
        const auto returnedData = reply->readAll();

      //Load it in as the logo
        App::Get()->mainWindow()->mainPage()->SetSvg(returnedData);
    }
    reply->deleteLater();
  });
}