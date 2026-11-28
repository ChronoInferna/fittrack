#ifndef FITTRACK_EXERCISE_H
#define FITTRACK_EXERCISE_H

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

#endif // FITTRACK_EXERCISE_H
