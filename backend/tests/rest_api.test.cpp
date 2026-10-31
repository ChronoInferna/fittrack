#define DROGON_TEST_MAIN

#include <chrono>
#include <print>

#include <drogon/drogon.h>
#include <drogon/drogon_test.h>
#include <json/json.h>

using namespace drogon;

namespace {

constexpr const char *BASE_URL = "http://127.0.0.1:8080";
constexpr const char *REGISTER_URL = "/api/v1/UserApi/register";
constexpr const char *LOGIN_URL = "/api/v1/UserApi/auth/login";

void SendPost(const std::string &path, const std::string &body,
              std::function<void(const HttpResponsePtr &)> callback) {
  std::println("Sending POST request to {} with body: {}", path, body);

  std::println("Creating HTTP client for base URL: {}", BASE_URL);
  auto client = HttpClient::newHttpClient(BASE_URL);

  std::println("Creating HTTP request for path: {}", path);
  auto request = HttpRequest::newHttpRequest();
  request->setMethod(Post);
  request->setPath(path);
  request->setContentTypeCode(CT_APPLICATION_JSON);
  request->setBody(body);

  std::println("Sending request to server...");
  client->sendRequest(request,
                      [client, callback = std::move(callback)](
                          ReqResult result, const HttpResponsePtr &response) {
                        if (result != ReqResult::Ok || !response) {
                          callback(nullptr);
                          return;
                        }

                        callback(response);
                      });
}

Json::Value MakeCredentials(const std::string &username,
                            const std::string &password) {
  Json::Value json;
  json["username"] = username;
  json["password"] = password;
  return json;
}

std::string ToString(const Json::Value &json) {
  Json::StreamWriterBuilder builder;
  return Json::writeString(builder, json);
}

std::string UniqueUsername(const std::string &prefix) {
  const auto timestamp =
      std::chrono::steady_clock::now().time_since_epoch().count();

  return prefix + "_" + std::to_string(timestamp);
}

} // namespace

// Valid registration followed by successful login.
DROGON_TEST(LoginValidCredentials) {
  std::println("Starting test: LoginValidCredentials");

  const auto username = UniqueUsername("login_valid_user");
  auto credentials = MakeCredentials(username, "password123");

  std::println("Registering user: {}", ToString(credentials));

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials](const HttpResponsePtr &registration) {
             REQUIRE(registration != nullptr);
             REQUIRE(registration->statusCode() == k201Created);
           });

  std::println("Logging in user: {}", ToString(credentials));

  SendPost(LOGIN_URL, ToString(credentials),
           [TEST_CTX, username](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k200OK);

             auto json = response->getJsonObject();
             REQUIRE(json != nullptr);

             CHECK((*json)["username"].asString() == username);

             CHECK((*json)["password"].asString().empty());
           });
}

// Existing user with an incorrect password.
DROGON_TEST(LoginIncorrectPassword) {
  const auto username = UniqueUsername("login_wrong_password");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX](const HttpResponsePtr &registration) {
             REQUIRE(registration != nullptr);
             REQUIRE(registration->statusCode() == k201Created);
           });

  auto wrongCredentials = MakeCredentials(username, "incorrect");

  SendPost(LOGIN_URL, ToString(wrongCredentials),
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k401Unauthorized);
           });
}

// Username does not exist.
DROGON_TEST(LoginNonexistentUser) {
  const auto username = UniqueUsername("non_existent_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(LOGIN_URL, ToString(credentials),
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k401Unauthorized);
           });
}

// Missing username.
DROGON_TEST(LoginMissingUsername) {
  Json::Value json;
  json["password"] = "password123";

  SendPost(LOGIN_URL, ToString(json),
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k400BadRequest);
           });
}

// Missing password.
DROGON_TEST(LoginMissingPassword) {
  Json::Value json;
  json["username"] = "some_user";

  SendPost(LOGIN_URL, ToString(json),
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k400BadRequest);
           });
}

// Invalid JSON syntax.
DROGON_TEST(LoginMalformedJson) {
  SendPost(LOGIN_URL, R"({"username": "broken", "password": )",
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k400BadRequest);
           });
}

// Empty username and password.
DROGON_TEST(LoginEmptyCredentials) {
  auto credentials = MakeCredentials("", "");

  SendPost(LOGIN_URL, ToString(credentials),
           [TEST_CTX](const HttpResponsePtr &response) {
             REQUIRE(response != nullptr);
             CHECK(response->statusCode() == k400BadRequest);
           });
}

int main(int argc, char **argv) {
  std::promise<void> started;
  auto ready = started.get_future();

  std::thread eventLoop([&started] {
    drogon::app().getLoop()->queueInLoop([&started] { started.set_value(); });

    drogon::app().run();
  });

  ready.get();

  const int status = drogon::test::run(argc, argv);

  drogon::app().getLoop()->queueInLoop([] { drogon::app().quit(); });

  eventLoop.join();

  return status;
}
