#ifndef FITTRACK_WORKOUTPLANMODULE_H
#define FITTRACK_WORKOUTPLANMODULE_H

#include <vector>

#include <QString>

#include "../../../shared/src/Structs/Exercise.h"
#include "../../../shared/src/Structs/User.h"

class WorkoutPlanModule {

  bool hasWorkoutPlan = false;
  QString gym;
  std::vector<Exercise> exercises;
  std::vector<User> gyms;
  std::vector<std::string> bodyParts;

public:
  [[nodiscard]] bool HasWorkoutPlan() const { return hasWorkoutPlan; }
  std::vector<Exercise> Exercises() { return exercises; }
  std::vector<User>& Gyms() { return gyms; }
  std::vector<std::string>& BodyParts() { return bodyParts; }

  //TODO inputs from Create Workout Plan page
  void CreateWorkoutPlan(QString, QString, QString);


  void GetGyms();

  void GetBodyParts();

  //Due to how the workout plan generation is written, the client is responsible for state

  void FinishWorkout();

  void SkipWorkout();

  void EndWorkoutPlan();

  ///Erases state for the next user
  void EraseAllData();
};

#endif // FITTRACK_WORKOUTPLANMODULE_H
