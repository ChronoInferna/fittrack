#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

class WorkoutApi : public HttpController<WorkoutApi> {

public:
  METHOD_LIST_BEGIN
  METHOD_ADD(WorkoutApi::getPlans, "/plans", Get, Options);
  METHOD_ADD(WorkoutApi::generate, "/generate", Post, Options);
  METHOD_ADD(WorkoutApi::swap, "/swap", Post, Options);
  METHOD_LIST_END

  // Gives every workout type and its days.
  void getPlans(const HttpRequestPtr &req,
                std::function<void(const HttpResponsePtr &)> &&callback);

  // Body: {"plan": "Push Pull Legs", "day": "Push", "equipment": [5, 10]}
  // equipment is the EquipmentType numbers the user can use.
  void generate(const HttpRequestPtr &req,
                std::function<void(const HttpResponsePtr &)> &&callback);

  // Body: {"exercise": "0025", "equipment": [5], "skip": ["0031"]}
  // Leave a taken machine out of equipment, and put the rest of the workout
  // in skip so it isn't offered again.
  void swap(const HttpRequestPtr &req,
            std::function<void(const HttpResponsePtr &)> &&callback);
};

} // namespace api::v1
