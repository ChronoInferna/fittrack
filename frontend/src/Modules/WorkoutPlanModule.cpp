#include "WorkoutPlanModule.h"

#include <QNetworkReply>
#include <QUrl>
#include <QJsonArray>

#include "../Util/HttpUtil.h"
#include "../Util/JsonUtil.h"

#include "../App.h"

void WorkoutPlanModule::CreateWorkoutPlan() {


  auto url = GetHost();
  url.setPath("/api/v1/WorkoutApi/plan");
  const QNetworkRequest request(url);

  QJsonObject json;

  gym = "UserB";
  json["gym"] = gym;
  json["primary"] = "chest";
  json["secondary"] = "upper arms";

  const auto jsonDoc = QJsonDocument(json);

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->post(
      request, jsonDoc.toJson());

  QObject::connect(reply, &QNetworkReply::finished, [=, this]() {
    const auto code =
      reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (code == 200) { // Successful
      hasWorkoutPlan = true;
      const auto returnedData = reply->readAll();
      const auto returnedJson = QJsonDocument::fromJson(returnedData);

      const auto jsonObject = returnedJson.object();

      exercises = ReadJsonAsExerciseArray(jsonObject);

      App::Get()->mainWindow()->homePage()->RefreshResumeWorkoutButton();
    }

    //TODO error reporting
  reply->deleteLater();
  });
}

void WorkoutPlanModule::FinishWorkout() {
  exercises.erase(exercises.begin());

  if (exercises.empty()) {
    EndWorkoutPlan();
  }
}

void WorkoutPlanModule::SkipWorkout() {

  auto url = GetHost();
  url.setPath("/api/v1/WorkoutApi/swap");
  const QNetworkRequest request(url);

  QJsonObject json;

  Exercise toSkip = *exercises.begin();
  exercises.erase(exercises.begin());

  gym = "UserB";
  json["gym"] = gym;
  json["exercise"] = toSkip.id.c_str();

  QJsonArray exerciseArray;

  for (const Exercise& ex : exercises) {
    exerciseArray.push_back(ex.id.c_str());
  }

  json["skip"] = exerciseArray;

  const auto jsonDoc = QJsonDocument(json);

  QNetworkReply *reply = App::Get()->moduleController()->qnam()->post(
      request, jsonDoc.toJson());

  QObject::connect(reply, &QNetworkReply::finished, [=, this]() {
    const auto code =
      reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();

    if (code == 200) { // Successful
      hasWorkoutPlan = true;
      const auto returnedData = reply->readAll();
      const auto returnedJson = QJsonDocument::fromJson(returnedData);

      const auto jsonObject = returnedJson.object();

      auto exs = ReadJsonAsExerciseArray(jsonObject);
      if (!exs.empty()) {
        auto ex = *exs.begin();
        exercises.insert(exercises.begin(), ex);
      }
      else {
        if (exercises.empty()) {
          EndWorkoutPlan();
        }
      }

      App::Get()->mainWindow()->resumeWorkout()->Refresh();
    }

    //TODO error reporting
  reply->deleteLater();
  });
}

void WorkoutPlanModule::EndWorkoutPlan() {
  hasWorkoutPlan = false;
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::homePage);
}