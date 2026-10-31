#define DROGON_TEST_MAIN

#include <drogon/drogon_test.h>
#include <print>

DROGON_TEST(SmokeTest) {
  std::println("TEST BODY EXECUTED");
  CHECK(true);
}

int main(int argc, char **argv) {
  std::println("ENTERING TEST RUNNER");
  return drogon::test::run(argc, argv);
}
