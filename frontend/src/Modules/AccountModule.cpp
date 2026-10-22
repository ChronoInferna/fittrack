#include "AccountModule.h"

#include <QDebug>
#include <QNetworkReply>
#include <QUrl>

#include "../Util/HttpUtil.h"
#include "../Util/JsonUtil.h"
#include "ModuleController.h"

#include "../App.h"

void AccountModule::AttemptLogIn(const User &user) {
  auto url = GetHost();
  url.setPath("/api/v1/UserApi/login");
  const QNetworkRequest request(url);

  const auto jsonDoc = QJsonDocument(ToJson(user));

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->get(
      request, jsonDoc.toJson()); // TODO should be get or post?

  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    if (reply->error() == QNetworkReply::NoError) {
      auto code =
          reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

      if (code == 200) { // Successful
        // ToDo read in real user data
        // ToDo read in user authentication cookie or whatever
        App::Get()->moduleController()->accountModule()->LogIn(user);
        App::Get()->frontPage()->loginWindow()->accept();
      }
      if (code == 404) { // Incorrect
        App::Get()->frontPage()->loginWindow()->ShowLogInError();
      }
    } else {
      App::Get()->frontPage()->loginWindow()->ShowGeneralError();
    }
    reply->deleteLater();
  });
}

void AccountModule::AttemptSignUp(const User &user) {
  auto url = GetHost();
  url.setPath("/api/v1/UserApi/register");
  const QNetworkRequest request(url);

  const auto jsonDoc = QJsonDocument(ToJson(user));

  QNetworkReply *reply =
      App::Get()->moduleController()->qnam()->post(request, jsonDoc.toJson());

  QObject::connect(reply, &QNetworkReply::finished, [=]() {
    if (reply->error() == QNetworkReply::NoError) {
      auto code =
          reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

      if (code == 201) { // Successful
        // ToDo read in user authentication cookie or whatever
        App::Get()->moduleController()->accountModule()->LogIn(user);
        App::Get()->frontPage()->userRegistrationWindow()->accept();
      } else if (code == 409) { // Account already exists error
        App::Get()
            ->frontPage()
            ->userRegistrationWindow()
            ->ShowUsernameAlreadyExists();
      }
    } else {
      App::Get()->frontPage()->userRegistrationWindow()->ShowGeneralError();
      // Do something
    }
    reply->deleteLater();
  });
}

void AccountModule::LogIn(User user) {
  user.SetPassword(""); // Don't want to store the password.
  currentUser = user;
}
