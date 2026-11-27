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
                             const std::string &bodyPart,
                             const std::vector<std::string> &secondaryBodyParts,
                             const std::string &equipment) {
  return {id,   "exercise " + id,   category,  bodyPart,
          "",   {},                 secondaryBodyParts,
          equipment, ""};
}

// A few exercises, enough to check the rules.
const std::vector<Exercise> exercises = {
    MakeExercise("1", "chest press", "chest", {}, "body weight"),
    MakeExercise("2", "chest press", "chest", {"upper arms"}, "dumbbell"),
    MakeExercise("3", "chest press", "chest", {"shoulders", "upper arms"},
                 "leverage machine"),
    MakeExercise("4", "chest fly", "chest", {"shoulders"}, "cable"),
    MakeExercise("5", "row", "back", {"upper arms"}, "dumbbell"),
    MakeExercise("6", "row", "back", {"lower arms", "upper arms"},
                 "body weight"),
    MakeExercise("7", "biceps curl", "upper arms", {"lower arms"}, "dumbbell"),
    MakeExercise("8", "forearm", "lower arms", {}, "body weight"),
    MakeExercise("9", "other", "neck", {"back"}, "body weight"), // A stretch
    MakeExercise("10", "shoulder press", "shoulders", {"upper arms"},
                 "dumbbell"),
    MakeExercise("11", "triceps extension", "upper arms", {}, "cable"),
};

const std::set<std::string> fullGym = {"dumbbell", "leverage machine", "cable"};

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
    "category": "chest press", "body_part": "chest", "target": "chest",
    "secondary_muscles": ["shoulders", "triceps"],
    "secondary_body_parts": ["shoulders", "upper arms"],
    "equipment": "barbell", "instructions": "Press the bar."}])";

  auto loaded = LoadExercises(path.string());
  std::filesystem::remove(path);

  REQUIRE(loaded.size() == 1);
  CHECK(loaded[0].id == "0025");
  CHECK(loaded[0].name == "barbell bench press");
  CHECK(loaded[0].category == "chest press");
  CHECK(loaded[0].bodyPart == "chest");
  CHECK(loaded[0].target == "chest");
  std::vector<std::string> muscles = {"shoulders", "triceps"};
  CHECK(loaded[0].secondaryMuscles == muscles);
  std::vector<std::string> parts = {"shoulders", "upper arms"};
  CHECK(loaded[0].secondaryBodyParts == parts);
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

DROGON_TEST(BodyPartsLeaveOutStretches) {
  std::vector<std::string> parts = {"back", "chest", "lower arms",
                                    "shoulders", "upper arms"};
  CHECK(BodyParts(exercises) == parts);
}

DROGON_TEST(EachBodyPartGetsItsOwnExercises) {
  // Three chest, then two upper arms and one shoulders. For chest, 3 works
  // both other body parts, so it's picked first, then 2 and 4, which work
  // one each, over 1.
  for (std::uint32_t seed = 0; seed < 20; seed++) {
    auto plan = MakePlan(exercises, "chest", "upper arms", "shoulders",
                         fullGym, seed);

    CHECK(plan.error.empty());
    REQUIRE(plan.exercises.size() == 6);
    CHECK(plan.exercises[0].id == "3");

    std::set<std::string> chest = {plan.exercises[0].id, plan.exercises[1].id,
                                   plan.exercises[2].id};
    std::set<std::string> expectedChest = {"2", "3", "4"};
    CHECK(chest == expectedChest);

    std::set<std::string> rest = {plan.exercises[3].id, plan.exercises[4].id,
                                  plan.exercises[5].id};
    std::set<std::string> expectedRest = {"7", "10", "11"};
    CHECK(rest == expectedRest);
  }
}

DROGON_TEST(PlansOnlyUseTheGymsEquipment) {
  // Only two chest exercises work with dumbbells, so the plan has two.
  for (std::uint32_t seed = 0; seed < 20; seed++) {
    auto plan = MakePlan(exercises, "chest", "", "", {"dumbbell"}, seed);

    CHECK(plan.error.empty());
    std::set<std::string> expected = {"1", "2"};
    CHECK(Ids(plan.exercises) == expected);
  }
}

DROGON_TEST(ExercisesForOtherBodyPartsDontCount) {
  // Both rows work upper arms, but upper arms and lower arms still get
  // their own exercises. Only one upper arms exercise works with dumbbells.
  auto plan =
      MakePlan(exercises, "back", "upper arms", "lower arms", {"dumbbell"}, 1);

  CHECK(plan.error.empty());
  std::set<std::string> expected = {"5", "6", "7", "8"};
  CHECK(Ids(plan.exercises) == expected);
}

DROGON_TEST(LaterBodyPartsPreferWorkingMoreOfThePlan) {
  // For upper arms, the curl (7) also works lower arms, so it beats the
  // triceps extension (11).
  for (std::uint32_t seed = 0; seed < 20; seed++) {
    auto plan = MakePlan(exercises, "chest", "lower arms", "upper arms",
                         fullGym, seed);

    auto ids = Ids(plan.exercises);
    CHECK(ids.contains("7"));
    CHECK(!ids.contains("11"));
  }
}

DROGON_TEST(PickingABodyPartTwiceDoesntAddMore) {
  auto plan = MakePlan(exercises, "chest", "chest", "", fullGym, 1);

  CHECK(plan.exercises.size() == 3);
}

DROGON_TEST(NoExerciseIsUsedTwice) {
  auto plan = MakePlan(exercises, "chest", "back", "lower arms", fullGym, 1);

  CHECK(Ids(plan.exercises).size() == plan.exercises.size());
}

DROGON_TEST(GivesAnErrorWhenNoPlanFits) {
  auto none = MakePlan(exercises, "", "chest", "", fullGym, 1);
  CHECK(none.error == "Pick a primary body part");

  auto noLegs = MakePlan(exercises, "lower legs", "", "", fullGym, 1);
  CHECK(noLegs.error == "No lower legs exercise fits this gym's equipment");
  CHECK(noLegs.exercises.empty());

  // The only shoulders exercise needs dumbbells.
  auto noShoulders = MakePlan(exercises, "chest", "", "shoulders", {}, 1);
  CHECK(noShoulders.error == "No shoulders exercise fits this gym's equipment");
  CHECK(noShoulders.exercises.empty());

  // The only neck exercise is a stretch.
  auto noNeck = MakePlan(exercises, "neck", "", "", fullGym, 1);
  CHECK(!noNeck.error.empty());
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
  CHECK(SwapOptions(exercises, exercises[8], {}, {}).empty());
}

// The rest check the real exercises.

DROGON_TEST(EveryBodyPartWorksWithAFullGym) {
  auto all = LoadExercises(FITTRACK_EXERCISE_FILE);
  auto equipment = AllEquipment(all);

  for (const auto &part : BodyParts(all)) {
    auto plan = MakePlan(all, part, "", "", equipment, 1);
    CHECK(plan.error.empty());
    REQUIRE(plan.exercises.size() == 3);
    for (const auto &exercise : plan.exercises) {
      CHECK(exercise.bodyPart == part);
    }

    CHECK(MakePlan(all, "chest", part, "", equipment, 1).error.empty());
    CHECK(MakePlan(all, "chest", "back", part, equipment, 1).error.empty());
  }
}

DROGON_TEST(MostBodyPartsWorkWithNoEquipment) {
  auto all = LoadExercises(FITTRACK_EXERCISE_FILE);

  // Nothing for these body parts works without equipment.
  std::set<std::string> needEquipment = {"lower arms", "shoulders"};

  for (const auto &part : BodyParts(all)) {
    auto plan = MakePlan(all, part, "", "", {}, 1);
    CHECK(plan.error.empty() == !needEquipment.contains(part));
    for (const auto &exercise : plan.exercises) {
      CHECK((exercise.equipment == "body weight" ||
             exercise.equipment == "assisted"));
    }

    auto withChest = MakePlan(all, "chest", part, "", {}, 1);
    CHECK(withChest.error.empty() == !needEquipment.contains(part));
  }
}

int main(int argc, char **argv) { return drogon::test::run(argc, argv); }
