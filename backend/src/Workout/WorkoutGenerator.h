#ifndef FITTRACK_WORKOUTGENERATOR_H
#define FITTRACK_WORKOUTGENERATOR_H

#include <cstdint>
#include <set>
#include <string>
#include <vector>

// One exercise from assets/exercises.json. Exercises with the same category
// work the same muscles, so they can be swapped for each other.
struct Exercise {
  std::string id;
  std::string name;
  std::string category;
  std::string target;
  std::string equipment;
  std::string instructions;
};

// One spot in a workout day. Any exercise in the category can fill it.
struct Slot {
  std::string category;
  int sets;
  std::string reps;
};

// One day of a workout type, like the Push day of Push Pull Legs.
struct WorkoutDay {
  std::string plan;
  std::string day;
  std::vector<Slot> slots;
};

struct WorkoutExercise {
  Exercise exercise;
  int sets;
  std::string reps;
};

extern const std::vector<WorkoutDay> workoutDays;

std::vector<Exercise> LoadExercises(const std::string &path);

const WorkoutDay *FindDay(const std::string &plan, const std::string &day);

const Exercise *FindExercise(const std::vector<Exercise> &exercises,
                             const std::string &id);

// Picks an exercise for each slot of the day.
std::vector<WorkoutExercise>
GenerateWorkout(const std::vector<Exercise> &exercises, const WorkoutDay &day,
                const std::set<std::string> &equipment, std::uint32_t seed);

// Gives the exercises that can replace this one.
std::vector<Exercise> SwapOptions(const std::vector<Exercise> &exercises,
                                  const Exercise &current,
                                  const std::set<std::string> &equipment,
                                  const std::set<std::string> &skip);

#endif // FITTRACK_WORKOUTGENERATOR_H
