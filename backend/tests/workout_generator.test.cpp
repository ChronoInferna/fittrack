#define DROGON_TEST_MAIN

#include <drogon/drogon_test.h>

#include <filesystem>
#include <fstream>
#include <set>
#include <string>
#include <vector>

#include "../src/Workout/WorkoutGenerator.h"

namespace {

static Exercise MakeExercise(const std::string &id, const std::string &category,
                             const std::string &equipment) {
  return {id, "exercise " + id, category, "", equipment, ""};
}

// A few exercises, enough to check the rules.
const std::vector<Exercise> exercises = {
    MakeExercise("1", "chest press", "body weight"),
    MakeExercise("2", "chest press", "dumbbell"),
    MakeExercise("3", "chest press", "leverage machine"),
    MakeExercise("4", "chest fly", "cable"),
    MakeExercise("5", "row", "dumbbell"),
    MakeExercise("6", "row", "body weight"),
    MakeExercise("7", "other", "body weight"),
};

static std::set<std::string> Ids(const std::vector<Exercise> &list) {
  std::set<std::string> ids;
  for (const auto &exercise : list) {
    ids.insert(exercise.id);
  }
  return ids;
}

// Every piece of equipment the exercises use.
static std::set<std::string> AllEquipment(const std::vector<Exercise> &list) {
  std::set<std::string> equipment;
  for (const auto &exercise : list) {
    equipment.insert(exercise.equipment);
  }
  return equipment;
}

} // namespace

DROGON_TEST(LoadExercisesReadsTheFile) {
  auto path = std::filesystem::temp_directory_path() / "fittrack_exercises.json";
  std::ofstream(path) << R"([{"id": "0025", "name": "barbell bench press",
    "category": "chest press", "target": "pectorals", "equipment": "barbell",
    "instructions": "Press the bar."}])";

  auto loaded = LoadExercises(path.string());
  std::filesystem::remove(path);

  REQUIRE(loaded.size() == 1);
  CHECK(loaded[0].id == "0025");
  CHECK(loaded[0].name == "barbell bench press");
  CHECK(loaded[0].category == "chest press");
  CHECK(loaded[0].target == "pectorals");
  CHECK(loaded[0].equipment == "barbell");
  CHECK(loaded[0].instructions == "Press the bar.");
}

DROGON_TEST(LoadExercisesRejectsBadFiles) {
  CHECK_THROWS(LoadExercises("no_such_file.json"));

  auto path = std::filesystem::temp_directory_path() / "fittrack_bad.json";
  std::ofstream(path) << R"({"not": "a list"})";
  CHECK_THROWS(LoadExercises(path.string()));
  std::filesystem::remove(path);
}

DROGON_TEST(EachSlotGetsAnExerciseItCanDo) {
  WorkoutDay day = {"Test", "Test", {{"chest press", 4, "6-10"},
                                     {"row", 3, "8-12"}}};

  for (std::uint32_t seed = 0; seed < 20; seed++) {
    auto workout = GenerateWorkout(exercises, day, {"dumbbell"}, seed);

    REQUIRE(workout.size() == 2);
    CHECK(workout[0].exercise.category == "chest press");
    CHECK(workout[0].exercise.equipment != "leverage machine");
    CHECK(workout[0].sets == 4);
    CHECK(workout[0].reps == "6-10");
    CHECK(workout[1].exercise.category == "row");
  }
}

DROGON_TEST(NoExerciseIsUsedTwice) {
  // Only two chest presses work without the machine, so the third slot is
  // left out.
  WorkoutDay day = {"Test", "Test", {{"chest press", 3, "10"},
                                     {"chest press", 3, "10"},
                                     {"chest press", 3, "10"}}};

  for (std::uint32_t seed = 0; seed < 20; seed++) {
    auto workout = GenerateWorkout(exercises, day, {"dumbbell"}, seed);

    REQUIRE(workout.size() == 2);
    CHECK(workout[0].exercise.id != workout[1].exercise.id);
  }
}

DROGON_TEST(UsesTheBackupWhenNothingFits) {
  // The only fly needs a cable, so the backup (chest press) fills the slot.
  WorkoutDay day = {"Test", "Test", {{"chest fly", 3, "12"}}};
  auto workout = GenerateWorkout(exercises, day, {}, 1);

  REQUIRE(workout.size() == 1);
  CHECK(workout[0].exercise.id == "1");
}

DROGON_TEST(LeavesOutSlotsNothingCanFill) {
  WorkoutDay day = {"Test", "Test", {{"calf raise", 3, "12"},
                                     {"row", 3, "12"}}};
  auto workout = GenerateWorkout(exercises, day, {}, 1);

  REQUIRE(workout.size() == 1);
  CHECK(workout[0].exercise.id == "6");
}

DROGON_TEST(SwapGivesTheSameCategory) {
  // Swapping the dumbbell press when the gym has a machine but no dumbbells.
  auto options = SwapOptions(exercises, exercises[1], {"leverage machine"}, {});
  std::set<std::string> expected = {"1", "3"};
  CHECK(Ids(options) == expected);

  // Skipped ids, like the rest of the workout, aren't offered.
  auto skipped =
      SwapOptions(exercises, exercises[1], {"leverage machine"}, {"1"});
  CHECK(Ids(skipped) == std::set<std::string>{"3"});
}

DROGON_TEST(SwapUsesTheBackupWhenNothingElseFits) {
  // Swapping the cable fly: no other fly, so chest presses are offered.
  auto options = SwapOptions(exercises, exercises[3], {"dumbbell"}, {});
  std::set<std::string> expected = {"1", "2"};
  CHECK(Ids(options) == expected);
}

DROGON_TEST(StretchesHaveNoSwaps) {
  CHECK(SwapOptions(exercises, exercises[6], {}, {}).empty());
}

DROGON_TEST(FindDayFindsDays) {
  REQUIRE(FindDay("Push Pull Legs", "Push") != nullptr);
  CHECK(FindDay("Push Pull Legs", "Push")->slots.size() == 6);
  CHECK(FindDay("Push Pull Legs", "Arms") == nullptr);
}

// The rest check the real exercises against the workout days.

DROGON_TEST(EveryDayFillsWithAFullGym) {
  auto all = LoadExercises(FITTRACK_EXERCISE_FILE);

  for (const auto &day : workoutDays) {
    auto workout = GenerateWorkout(all, day, AllEquipment(all), 3);

    REQUIRE(workout.size() == day.slots.size());
    for (size_t i = 0; i < workout.size(); i++) {
      CHECK(workout[i].exercise.category == day.slots[i].category);
    }
  }
}

DROGON_TEST(EveryDayWorksWithNoEquipment) {
  auto all = LoadExercises(FITTRACK_EXERCISE_FILE);

  for (const auto &day : workoutDays) {
    // Lateral raises have no body weight version or backup, so they're
    // the only slots that get left out.
    size_t lateralRaises = 0;
    for (const auto &slot : day.slots) {
      if (slot.category == "lateral raise") {
        lateralRaises++;
      }
    }

    for (std::uint32_t seed = 0; seed < 10; seed++) {
      auto workout = GenerateWorkout(all, day, {}, seed);

      CHECK(workout.size() == day.slots.size() - lateralRaises);
      for (const auto &item : workout) {
        CHECK((item.exercise.equipment == "body weight" ||
               item.exercise.equipment == "assisted"));
      }
    }
  }
}

int main(int argc, char **argv) { return drogon::test::run(argc, argv); }
