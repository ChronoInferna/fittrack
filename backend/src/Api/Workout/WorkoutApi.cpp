#include "WorkoutApi.hpp"

#include <algorithm>
#include <filesystem>
#include <optional>
#include <random>
#include <set>
#include <spanstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "../../Util/DataTypeUtil.h"
#include "../../Util/HttpUtils.h"
#include "../../Workout/WorkoutGenerator.h"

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

// Reads a body part like "chest". A missing one is "".
// Gives nothing if it isn't a string.
static std::optional<std::string> ReadPart(const Json::Value &part) {
  if (part.isNull()) {
    return "";
  }

  if (!part.isString()) {
    return std::nullopt;
  }

  return part.asString();
}

// Gives the first body part that isn't in the list, or "" if they all are.
static std::string FindUnknown(const std::vector<std::string> &parts) {
  const auto known = BodyParts(Exercises());
  for (const auto &part : parts) {
    if (!part.empty() && std::ranges::find(known, part) == known.end()) {
      return part;
    }
  }
  return "";
}

// Gives the id of the gym account with this username.
// If there's no such gym, it sends back 404 (no account)
// or 403 (not a gym) and gives nothing.
static std::optional<int>
FindGymOrSendError(const std::string &username, const HttpRequestPtr &req,
                   std::function<void(const HttpResponsePtr &)> &callback) {
  const auto rows = app().getDbClient()->execSqlSync(
      "SELECT id, account_type FROM users WHERE username = $1", username);

  if (rows.empty()) {
    SendStatus(req, callback, k404NotFound);
    return std::nullopt;
  }

  if (rows[0]["account_type"].as<std::string>() != "gym") {
    SendStatus(req, callback, k403Forbidden);
    return std::nullopt;
  }

  return rows[0]["id"].as<int>();
}

// The equipment names in the gym's list, like "dumbbell".
static std::set<std::string> GymEquipment(int gymId) {
  const auto rows = app().getDbClient()->execSqlSync(
      "SELECT equipment_type FROM gym_equipment WHERE user_id = $1", gymId);

  std::set<std::string> equipment;
  for (const auto &row : rows) {
    equipment.insert(row["equipment_type"].as<std::string>());
  }
  return equipment;
}

// Marks one more piece of each equipment type the plan uses as in use,
// but never more than the gym has. Body weight isn't in the gym's list,
// so nothing changes for it.
static void MarkInUse(int gymId, const std::vector<Exercise> &exercises) {
  std::set<std::string> equipment;
  for (const auto &exercise : exercises) {
    equipment.insert(exercise.equipment);
  }

  // Everything done through the transaction is saved together.
  const auto transaction = app().getDbClient()->newTransaction();
  for (const auto &name : equipment) {
    transaction->execSqlSync(
        "UPDATE gym_equipment SET in_use = LEAST(in_use + 1, count) "
        "WHERE user_id = $1 AND equipment_type = $2",
        gymId, name);
  }
}

static Json::Value ToJson(const std::vector<std::string> &names) {
  Json::Value json(Json::arrayValue);
  for (const auto &name : names) {
    json.append(name);
  }
  return json;
}

static Json::Value ToJson(const Exercise &exercise) {
  Json::Value json;
  json["id"] = exercise.id;
  json["name"] = exercise.name;
  json["category"] = exercise.category;
  json["body_part"] = exercise.bodyPart;
  json["target"] = exercise.target;
  json["secondary_muscles"] = ToJson(exercise.secondaryMuscles);
  json["secondary_body_parts"] = ToJson(exercise.secondaryBodyParts);
  // The EquipmentType number. Body weight is 0.
  json["equipment"] =
      static_cast<int>(DBNameToEquipmentType(exercise.equipment));
  json["instructions"] = exercise.instructions;
  return json;
}

static void SendJson(const Json::Value &json, const HttpRequestPtr &req,
                     std::function<void(const HttpResponsePtr &)> &callback,
                     HttpStatusCode code = k200OK) {
  auto response = HttpResponse::newHttpJsonResponse(json);
  SetCodeAndHeaders(response, req, callback, code);
}

// Sends {"error": message} so the page can show what went wrong.
static void SendError(const std::string &message, const HttpRequestPtr &req,
                      std::function<void(const HttpResponsePtr &)> &callback,
                      HttpStatusCode code) {
  Json::Value json;
  json["error"] = message;
  SendJson(json, req, callback, code);
}

} // namespace

namespace api::v1 {

void WorkoutApi::getGyms(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  const auto rows = app().getDbClient()->execSqlSync(
      "SELECT username, COALESCE(organization, '') AS organization "
      "FROM users WHERE account_type = 'gym' ORDER BY username");

  Json::Value gyms(Json::arrayValue);
  for (const auto &row : rows) {
    Json::Value gym;
    gym["username"] = row["username"].as<std::string>();
    gym["organization"] = row["organization"].as<std::string>();
    gyms.append(gym);
  }

  Json::Value json;
  json["gyms"] = gyms;
  SendJson(json, req, callback);
}

void WorkoutApi::getBodyParts(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {
  Json::Value json;
  json["body_parts"] = ToJson(BodyParts(Exercises()));
  SendJson(json, req, callback);
}

void WorkoutApi::createPlan(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback) {

  // Turn the plain text into JSON.
  auto json = ParseJson(req);
  if (!json) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  auto primary = ReadPart((*json)["primary"]);
  auto secondary = ReadPart((*json)["secondary"]);
  auto tertiary = ReadPart((*json)["tertiary"]);
  if (!primary || !secondary || !tertiary) {
    SendStatus(req, callback, k400BadRequest);
    return;
  }

  // Every body part has to be one the lists offer.
  auto unknown = FindUnknown({*primary, *secondary, *tertiary});
  if (!unknown.empty()) {
    SendError("Unknown body part: " + unknown, req, callback, k400BadRequest);
    return;
  }

  auto gymId = FindGymOrSendError((*json)["gym"].asString(), req, callback);
  if (!gymId) {
    return;
  }

  // A random seed gives a different plan each time.
  auto plan = MakePlan(Exercises(), *primary, *secondary, *tertiary,
                       GymEquipment(*gymId), std::random_device()());
  if (!plan.error.empty()) {
    SendError(plan.error, req, callback, k422UnprocessableEntity);
    return;
  }

  MarkInUse(*gymId, plan.exercises);

  Json::Value exercises(Json::arrayValue);
  for (const auto &exercise : plan.exercises) {
    exercises.append(ToJson(exercise));
  }

  Json::Value result;
  result["exercises"] = exercises;
  SendJson(result, req, callback);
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

  auto gymId = FindGymOrSendError((*json)["gym"].asString(), req, callback);
  if (!gymId) {
    return;
  }

  std::set<std::string> skip;
  for (const auto &id : (*json)["skip"]) {
    skip.insert(id.asString());
  }

  Json::Value options(Json::arrayValue);
  for (const auto &option :
       SwapOptions(allExercises, *current, GymEquipment(*gymId), skip)) {
    options.append(ToJson(option));
  }

  Json::Value result;
  result["options"] = options;
  SendJson(result, req, callback);
}

} // namespace api::v1
