#ifndef FITTRACK_WORKOUTPLANMODULE_H
#define FITTRACK_WORKOUTPLANMODULE_H

#include <vector>

#include <QString>

#include "../../../shared/src/Structs/Exercise.h"

class WorkoutPlanModule {

  bool hasWorkoutPlan = false;
  QString gym;
  std::vector<Exercise> exercises;

public:
  [[nodiscard]] bool HasWorkoutPlan() const { return hasWorkoutPlan; }
  std::vector<Exercise> Exercises() { return exercises; }

  //TODO inputs from Create Workout Plan page
  void CreateWorkoutPlan();


  //Due to how the workout plan generation is written, the client is responsible for state

  void FinishWorkout();

  void SkipWorkout();

  void EndWorkoutPlan();
};

#endif // FITTRACK_WORKOUTPLANMODULE_H
