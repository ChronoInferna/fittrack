#include "WorkoutApi.hpp"

#include <filesystem>
#include <optional>
#include <random>
#include <set>
#include <spanstream>
#include <stdexcept>
#include <string>

#include "../Util/DataTypeUtil.h"
#include "../Util/HttpUtils.h"
#include "../Workout/WorkoutGenerator.h"

namespace {

static std::optional<Json::Value> ParseJson(const HttpRequestPtr &req) {
  Json::CharReaderBuilder builder;
  Json::Value json;
  std::string errors;

  std::ispanstream stream(req->body());

  if (!Json::parseFromStream(builder, stream, &json, &errors)) {
    return std::nullopt;
  }

  if (!json.isObject()) {
    return std::nullopt;
  }

  return json;
}

// Reads exercises.json the first time it's needed, from the same folders
// backend.cpp looks in for config.json.
static const std::vector<Exercise> &Exercises() {
  static const auto exercises = [] {
    for (std::string path :
         {"exercises.json", "assets/exercises.json", "../assets/exercises.json",
          "../../assets/exercises.json"}) {
      if (std::filesystem::exists(path)) {
        return LoadExercises(path);
      }
    }
    throw std::runtime_error("Could not find exercises.json");
  }();

  return exercises;
}

// Turns the EquipmentType numbers in the request into the names the
// exercises use, like "dumbbell".
static std::set<std::string> ReadEquipment(const Json::Value &json) {
  std::set<std::string> equipment;
  for (const auto &type : json["equipment"]) {
    if (type.asInt() > none && type.asInt() <= wheelRoller) {
      equipment.insert(
          EquipmentTypeToDBName(static_cast<EquipmentType>(type.asInt())));
    }
  }
  return equipment;
}

static Json::Value ToJson(const Exercise &exercise) {
  Json::Value json;
  json["id"] = exercise.id;
  json["name"] = exercise.name;
  json["category"] = exercise.category;
  json["target"] = exercise.target;
  // The EquipmentType number. Body weight is 0.
  json["equipment"] =
      static_cast<int>(DBNameToEquipmentType(exercise.equipment));
  json["instructions"] = exercise.instructions;
  return json;
}

} // namespace

namespace api::v1 {

void WorkoutApi::getPlans(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  Json::Value days(Json::arrayValue);
  for (const auto &workoutDay : workoutDays) {
    Json::Value day;
    day["plan"] = workoutDay.plan;
    day["day"] = workoutDay.day;
    days.append(day);
  }

  Json::Value json;
  json["days"] = days;
  auto response = HttpResponse::newHttpJsonResponse(json);
  SetCodeAndHeaders(response, req, callback, k200OK);
}

void WorkoutApi::generate(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Find the day the user picked.
  auto day = FindDay((*json)["plan"].asString(), (*json)["day"].asString());
  if (!day) {
    SendStatus(req, callback, k404NotFound);
    return;
  }

  // A random seed gives a different workout each time.
  auto workout = GenerateWorkout(Exercises(), *day, ReadEquipment(*json),
                                 std::random_device()());

  Json::Value exercises(Json::arrayValue);
  for (const auto &item : workout) {
    auto exercise = ToJson(item.exercise);
    exercise["sets"] = item.sets;
    exercise["reps"] = item.reps;
    exercises.append(exercise);
  }

  Json::Value result;
  result["exercises"] = exercises;
  auto response = HttpResponse::newHttpJsonResponse(result);
  SetCodeAndHeaders(response, req, callback, k200OK);
}

void WorkoutApi::swap(const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Find the exercise being swapped out.
  const auto &allExercises = Exercises();
  auto current = FindExercise(allExercises, (*json)["exercise"].asString());
  if (!current) {
    SendStatus(req, callback, k404NotFound);
    return;
  }

  std::set<std::string> skip;
  for (const auto &id : (*json)["skip"]) {
    skip.insert(id.asString());
  }

  Json::Value options(Json::arrayValue);
  for (const auto &option :
       SwapOptions(allExercises, *current, ReadEquipment(*json), skip)) {
    options.append(ToJson(option));
  }

  Json::Value result;
  result["options"] = options;
  auto response = HttpResponse::newHttpJsonResponse(result);
  SetCodeAndHeaders(response, req, callback, k200OK);
}

} // namespace api::v1
