#include "WorkoutGenerator.h"

#include <fstream>
#include <map>
#include <random>
#include <stdexcept>

#include <json/json.h>

// Each day lists its slots with the big lifts first.
const std::vector<WorkoutDay> workoutDays = {
    {"Push Pull Legs", "Push", {
        {"chest press", 4, "6-10"},
        {"incline chest press", 3, "8-12"},
        {"shoulder press", 3, "8-12"},
        {"chest fly", 3, "10-15"},
        {"lateral raise", 3, "12-15"},
        {"triceps extension", 3, "10-15"},
    }},
    {"Push Pull Legs", "Pull", {
        {"vertical pull", 4, "6-10"},
        {"row", 4, "8-12"},
        {"pullover", 3, "10-15"},
        {"rear delt", 3, "12-15"},
        {"biceps curl", 3, "8-12"},
        {"biceps curl", 3, "10-15"},
    }},
    {"Push Pull Legs", "Legs", {
        {"squat", 4, "6-10"},
        {"hip hinge", 3, "8-10"},
        {"lunge", 3, "10-12"},
        {"leg curl", 3, "10-15"},
        {"leg extension", 3, "12-15"},
        {"calf raise", 4, "12-15"},
    }},
    {"Upper Lower", "Upper", {
        {"chest press", 4, "6-10"},
        {"row", 4, "6-10"},
        {"shoulder press", 3, "8-12"},
        {"vertical pull", 3, "8-12"},
        {"biceps curl", 3, "10-12"},
        {"triceps extension", 3, "10-12"},
    }},
    {"Upper Lower", "Lower", {
        {"squat", 4, "6-10"},
        {"hip hinge", 4, "6-10"},
        {"lunge", 3, "10-12"},
        {"leg curl", 3, "10-15"},
        {"calf raise", 3, "12-15"},
        {"leg raise", 3, "12-15"},
    }},
    {"Chest Back Legs Arms", "Chest", {
        {"chest press", 4, "6-10"},
        {"incline chest press", 4, "8-12"},
        {"chest fly", 3, "10-15"},
        {"shoulder press", 3, "8-12"},
        {"lateral raise", 3, "12-15"},
    }},
    {"Chest Back Legs Arms", "Back", {
        {"vertical pull", 4, "6-10"},
        {"row", 4, "8-12"},
        {"row", 3, "10-12"},
        {"pullover", 3, "10-15"},
        {"rear delt", 3, "12-15"},
        {"shrug", 3, "10-15"},
    }},
    {"Chest Back Legs Arms", "Legs", {
        {"squat", 4, "6-10"},
        {"hip hinge", 4, "8-10"},
        {"lunge", 3, "10-12"},
        {"leg extension", 3, "12-15"},
        {"leg curl", 3, "10-15"},
        {"calf raise", 4, "12-15"},
    }},
    {"Chest Back Legs Arms", "Arms", {
        {"biceps curl", 3, "8-12"},
        {"triceps press", 3, "8-12"},
        {"biceps curl", 3, "10-15"},
        {"triceps extension", 3, "10-15"},
        {"forearm", 3, "12-15"},
    }},
    {"Full Body", "Full Body", {
        {"squat", 3, "8-12"},
        {"chest press", 3, "8-12"},
        {"row", 3, "8-12"},
        {"hip hinge", 3, "8-12"},
        {"shoulder press", 3, "10-12"},
        {"plank", 3, "30 sec"},
    }},
    {"Cardio", "Cardio", {
        {"cardio", 1, "10 min"},
        {"power", 3, "10"},
        {"cardio", 3, "45 sec"},
        {"power", 3, "10"},
        {"plank", 3, "30 sec"},
        {"crunch", 3, "15-20"},
    }},
};

namespace {

// When nothing in a category can be done with the equipment, its backup is
// tried instead. Each backup works the same muscles.
const std::map<std::string, std::string> backups = {
    {"chest press", "incline chest press"},
    {"incline chest press", "chest press"},
    {"chest fly", "chest press"},
    {"shoulder press", "front raise"},
    {"lateral raise", "shoulder press"},
    {"front raise", "shoulder press"},
    {"rear delt", "row"},
    {"vertical pull", "row"},
    {"row", "vertical pull"},
    {"pullover", "vertical pull"},
    {"shrug", "row"},
    {"back extension", "hip hinge"},
    {"biceps curl", "vertical pull"},
    {"triceps extension", "triceps press"},
    {"triceps press", "triceps extension"},
    {"forearm", "vertical pull"}, // Pull-ups work the grip
    {"squat", "lunge"},
    {"lunge", "squat"},
    {"leg extension", "squat"},
    {"hip hinge", "glute bridge"},
    {"glute bridge", "hip hinge"},
    {"leg curl", "hip hinge"},
    {"calf raise", "lunge"},
    {"hip abduction", "glute bridge"},
    {"hip adduction", "lunge"},
    {"crunch", "leg raise"},
    {"leg raise", "crunch"},
    {"obliques", "crunch"},
    {"plank", "crunch"},
    {"cardio", "power"},
    {"power", "cardio"},
};

static bool CanDo(const Exercise &exercise,
                  const std::set<std::string> &equipment) {
  // "assisted" means a partner helps, so it doesn't need equipment either.
  return exercise.equipment == "body weight" ||
         exercise.equipment == "assisted" ||
         equipment.contains(exercise.equipment);
}

// Finds the exercises in the category that can be done with the equipment,
// leaving out the ids in skip.
static std::vector<Exercise> InCategory(const std::vector<Exercise> &exercises,
                                        const std::string &category,
                                        const std::set<std::string> &equipment,
                                        const std::set<std::string> &skip) {
  std::vector<Exercise> found;
  for (const auto &exercise : exercises) {
    if (exercise.category == category && CanDo(exercise, equipment) &&
        !skip.contains(exercise.id)) {
      found.push_back(exercise);
    }
  }
  return found;
}

// Same, but tries the category's backup if the category has nothing.
static std::vector<Exercise> Choices(const std::vector<Exercise> &exercises,
                                     const std::string &category,
                                     const std::set<std::string> &equipment,
                                     const std::set<std::string> &skip) {
  auto choices = InCategory(exercises, category, equipment, skip);
  if (choices.empty() && backups.contains(category)) {
    choices = InCategory(exercises, backups.at(category), equipment, skip);
  }
  return choices;
}

} // namespace

std::vector<Exercise> LoadExercises(const std::string &path) {
  // Throws if the file is missing or isn't JSON.
  std::ifstream file(path);
  Json::Value json;
  file >> json;

  if (!json.isArray()) {
    throw std::runtime_error(path + " should be a list of exercises");
  }

  std::vector<Exercise> exercises;
  for (const auto &item : json) {
    exercises.push_back({item["id"].asString(), item["name"].asString(),
                         item["category"].asString(), item["target"].asString(),
                         item["equipment"].asString(),
                         item["instructions"].asString()});
  }
  return exercises;
}

const WorkoutDay *FindDay(const std::string &plan, const std::string &day) {
  for (const auto &workoutDay : workoutDays) {
    if (workoutDay.plan == plan && workoutDay.day == day) {
      return &workoutDay;
    }
  }
  return nullptr;
}

const Exercise *FindExercise(const std::vector<Exercise> &exercises,
                             const std::string &id) {
  for (const auto &exercise : exercises) {
    if (exercise.id == id) {
      return &exercise;
    }
  }
  return nullptr;
}

std::vector<WorkoutExercise>
GenerateWorkout(const std::vector<Exercise> &exercises, const WorkoutDay &day,
                const std::set<std::string> &equipment, std::uint32_t seed) {
  std::mt19937 random(seed);
  std::vector<WorkoutExercise> workout;
  std::set<std::string> used;

  for (const auto &slot : day.slots) {
    auto choices = Choices(exercises, slot.category, equipment, used);

    // Leave the slot out if nothing fits, like lateral raises with no
    // equipment.
    if (choices.empty()) {
      continue;
    }

    auto pick = choices[random() % choices.size()];
    workout.push_back({pick, slot.sets, slot.reps});
    used.insert(pick.id);
  }

  return workout;
}

std::vector<Exercise> SwapOptions(const std::vector<Exercise> &exercises,
                                  const Exercise &current,
                                  const std::set<std::string> &equipment,
                                  const std::set<std::string> &skip) {
  // "other" is stretches and skills, so nothing in it is a fair swap.
  if (current.category == "other") {
    return {};
  }

  auto skipWithCurrent = skip;
  skipWithCurrent.insert(current.id);
  return Choices(exercises, current.category, equipment, skipWithCurrent);
}
