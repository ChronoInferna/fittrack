#ifndef FITTRACK_WORKOUTGENERATOR_H
#define FITTRACK_WORKOUTGENERATOR_H

#include <cstdint>
#include <set>
#include <string>
#include <vector>

// One exercise from assets/exercises.json.
// bodyPart is the body part it works most, like "chest", and
// secondaryBodyParts is the other body parts its secondary muscles are in.
// Exercises with the same category can be swapped for each other.
struct Exercise {
  std::string id;
  std::string name;
  std::string category;
  std::string bodyPart;
  std::string target;
  std::vector<std::string> secondaryMuscles;
  std::vector<std::string> secondaryBodyParts;
  std::string equipment;
  std::string instructions;
};

// The exercises picked for a plan. If no plan fits, error says why and
// exercises is empty.
struct Plan {
  std::vector<Exercise> exercises;
  std::string error;
};

std::vector<Exercise> LoadExercises(const std::string &path);

// The body parts a plan can be made for, like "chest" and "upper legs".
std::vector<std::string> BodyParts(const std::vector<Exercise> &exercises);

const Exercise *FindExercise(const std::vector<Exercise> &exercises,
                             const std::string &id);

// Picks three exercises for the primary body part, two for the secondary
// and one for the tertiary. Exercises that also work the plan's other body
// parts come first. secondary and tertiary can be "". equipment is what the
// gym has.
Plan MakePlan(const std::vector<Exercise> &exercises,
              const std::string &primary, const std::string &secondary,
              const std::string &tertiary,
              const std::set<std::string> &equipment, std::uint32_t seed);

// Gives the exercises that can replace this one.
std::vector<Exercise> SwapOptions(const std::vector<Exercise> &exercises,
                                  const Exercise &current,
                                  const std::set<std::string> &equipment,
                                  const std::set<std::string> &skip);

#endif // FITTRACK_WORKOUTGENERATOR_H
