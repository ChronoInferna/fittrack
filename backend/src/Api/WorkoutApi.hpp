#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

/// The routes behind the Create Workout page.
class WorkoutApi : public HttpController<WorkoutApi> {

public:
  METHOD_LIST_BEGIN
  METHOD_ADD(WorkoutApi::getGyms, "/gyms", Get, Options);
  METHOD_ADD(WorkoutApi::getBodyParts, "/bodyparts", Get, Options);
  METHOD_ADD(WorkoutApi::createPlan, "/plan", Post, Options);
  METHOD_ADD(WorkoutApi::swap, "/swap", Post, Options);
  METHOD_LIST_END

  /// Gives the gyms for the Gym list:
  /// {"gyms": [{"username": "testgym", "organization": "Test Gym"}, ...]}
  void getGyms(const HttpRequestPtr &req,
               std::function<void(const HttpResponsePtr &)> &&callback);

  /// Gives the body parts for the primary, secondary and tertiary lists:
  /// {"body_parts": ["back", "cardio", "chest", ...]}
  void getBodyParts(const HttpRequestPtr &req,
                    std::function<void(const HttpResponsePtr &)> &&callback);

  /// Body: {"gym": "testgym", "primary": "chest",
  ///        "secondary": "upper arms", "tertiary": "shoulders"}
  /// secondary and tertiary can be left out.
  /// Gives {"exercises": [...]} and marks the equipment they use as in use.
  /// If no plan fits, it sends 422 with {"error": "..."}.
  void createPlan(const HttpRequestPtr &req,
                  std::function<void(const HttpResponsePtr &)> &&callback);

  /// Body: {"gym": "testgym", "exercise": "0025", "skip": ["0031"]}
  /// Gives {"options": [...]}, the exercises that can replace this one with
  /// the gym's equipment. Put the rest of the plan in skip so it isn't
  /// offered again.
  void swap(const HttpRequestPtr &req,
            std::function<void(const HttpResponsePtr &)> &&callback);
};

} // namespace api::v1
