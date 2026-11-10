#define DROGON_TEST_MAIN

#include <arpa/inet.h>
#include <chrono>
#include <filesystem>
#include <netinet/in.h>
#include <print>
#include <sys/socket.h>
#include <unistd.h>

#include <drogon/drogon.h>
#include <drogon/drogon_test.h>
#include <json/json.h>

using namespace drogon;

namespace {

constexpr const char *BASE_URL = "http://127.0.0.1:8080";
constexpr const char *REGISTER_URL = "/api/v1/UserApi/register";
constexpr const char *LOGIN_URL = "/api/v1/UserApi/auth/login";

static bool IsPortInUse(int port) {
  int sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) return false;
  sockaddr_in addr{};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port);
  inet_pton(AF_INET, "127.0.0.1", &addr.sin_addr);
  bool inUse = (connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == 0);
  close(sock);
  return inUse;
}

void SendRequest(HttpMethod method, const std::string &path,
                 const std::string &body, const std::string &cookie,
                 std::function<void(const HttpResponsePtr &)> callback) {
  auto client = HttpClient::newHttpClient(BASE_URL);
  auto request = HttpRequest::newHttpRequest();
  request->setMethod(method);
  request->setPath(path);
  if (!body.empty()) {
    request->setContentTypeCode(CT_APPLICATION_JSON);
    request->setBody(body);
  }
  if (!cookie.empty()) {
    request->addCookie("JSESSIONID", cookie);
  }

  client->sendRequest(
      request,
      [client, callback = std::move(callback)](
          ReqResult result, const HttpResponsePtr &response) {
        if (result != ReqResult::Ok || !response) {
          callback(nullptr);
          return;
        }
        callback(response);
      });
}

void SendPost(const std::string &path, const std::string &body,
              std::function<void(const HttpResponsePtr &)> callback) {
  SendRequest(Post, path, body, "", std::move(callback));
}

void SendGet(const std::string &path, const std::string &cookie,
             std::function<void(const HttpResponsePtr &)> callback) {
  SendRequest(Get, path, "", cookie, std::move(callback));
}

void SendDelete(const std::string &path, const std::string &body,
                const std::string &cookie,
                std::function<void(const HttpResponsePtr &)> callback) {
  SendRequest(Delete, path, body, cookie, std::move(callback));
}

void SendPut(const std::string &path, const std::string &body,
             const std::string &cookie,
             std::function<void(const HttpResponsePtr &)> callback) {
  SendRequest(Put, path, body, cookie, std::move(callback));
}

void SendPostWithCookie(const std::string &path, const std::string &body,
                        const std::string &cookie,
                        std::function<void(const HttpResponsePtr &)> callback) {
  SendRequest(Post, path, body, cookie, std::move(callback));
}

std::string GetSessionId(const HttpResponsePtr &response) {
  if (!response) return "";
  const auto &cookie = response->getCookie("JSESSIONID");
  if (!cookie.value().empty()) {
    return cookie.value();
  }
  return "";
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
           [TEST_CTX, credentials, username](const HttpResponsePtr &registration) {
             REQUIRE(registration != nullptr);
             REQUIRE(registration->statusCode() == k201Created);

             std::println("Logging in user: {}", ToString(credentials));

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, username](const HttpResponsePtr &response) {
                        REQUIRE(response != nullptr);
                        CHECK(response->statusCode() == k200OK);

                        auto json = response->getJsonObject();
                        REQUIRE(json != nullptr);

                        CHECK((*json)["username"].asString() == username);
                        CHECK((*json)["password"].asString().empty());

                        // Verify that Drogon issued a session cookie
                        const auto &cookie = response->getCookie("JSESSIONID");
                        CHECK(!cookie.value().empty());
                      });
           });
}

// Session login and access protected /auth/me endpoint
DROGON_TEST(SessionLoginAndAuthMe) {
  std::println("Starting test: SessionLoginAndAuthMe");

  const auto username = UniqueUsername("session_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, username](const HttpResponsePtr &registration) {
             REQUIRE(registration != nullptr);
             REQUIRE(registration->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, username](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        CHECK(loginResp->statusCode() == k200OK);

                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        // Access protected /auth/me with session cookie
                        SendGet("/api/v1/UserApi/auth/me", sessionId,
                                [TEST_CTX, username](const HttpResponsePtr &meResp) {
                                  REQUIRE(meResp != nullptr);
                                  CHECK(meResp->statusCode() == k200OK);

                                  auto json = meResp->getJsonObject();
                                  REQUIRE(json != nullptr);
                                  CHECK((*json)["username"].asString() == username);
                                });
                      });
           });
}

// Protected /auth/me endpoint fails without session cookie
DROGON_TEST(SessionUnauthorizedWithoutCookie) {
  SendGet("/api/v1/UserApi/auth/me", "",
          [TEST_CTX](const HttpResponsePtr &response) {
            REQUIRE(response != nullptr);
            CHECK(response->statusCode() == k401Unauthorized);
          });
}

// Session logout invalidates the session
DROGON_TEST(SessionLogout) {
  const auto username = UniqueUsername("logout_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        // Logout with session
                        SendRequest(Post, "/api/v1/UserApi/auth/logout", "", sessionId,
                                    [TEST_CTX, sessionId](const HttpResponsePtr &logoutResp) {
                                      REQUIRE(logoutResp != nullptr);
                                      CHECK(logoutResp->statusCode() == k200OK);

                                      // Subsequent check to /auth/me should fail
                                      SendGet("/api/v1/UserApi/auth/me", sessionId,
                                              [TEST_CTX](const HttpResponsePtr &meResp) {
                                                REQUIRE(meResp != nullptr);
                                                CHECK(meResp->statusCode() == k401Unauthorized);
                                              });
                                    });
                      });
           });
}

// Account deletion with active session
DROGON_TEST(DeleteAccountWithSession) {
  const auto username = UniqueUsername("del_session_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, username](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, credentials, username](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        // Delete account using session
                        SendDelete("/api/v1/UserApi/delete", "", sessionId,
                                   [TEST_CTX, credentials, sessionId](const HttpResponsePtr &delResp) {
                                     REQUIRE(delResp != nullptr);
                                     CHECK(delResp->statusCode() == k200OK);

                                     auto json = delResp->getJsonObject();
                                     REQUIRE(json != nullptr);
                                     CHECK((*json)["message"].asString() == "Account successfully deleted");

                                     // Login should now fail with 401
                                     SendPost(LOGIN_URL, ToString(credentials),
                                              [TEST_CTX](const HttpResponsePtr &reLoginResp) {
                                                REQUIRE(reLoginResp != nullptr);
                                                CHECK(reLoginResp->statusCode() == k401Unauthorized);
                                              });

                                     // Session should no longer be valid
                                     SendGet("/api/v1/UserApi/auth/me", sessionId,
                                             [TEST_CTX](const HttpResponsePtr &meResp) {
                                               REQUIRE(meResp != nullptr);
                                               CHECK(meResp->statusCode() == k401Unauthorized);
                                             });
                                   });
                      });
           });
}

// Account deletion with credentials in body (unauthenticated session)
DROGON_TEST(DeleteAccountWithCredentials) {
  const auto username = UniqueUsername("del_cred_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             // Delete account passing credentials directly, no session cookie
             SendDelete("/api/v1/UserApi/delete", ToString(credentials), "",
                        [TEST_CTX, credentials](const HttpResponsePtr &delResp) {
                          REQUIRE(delResp != nullptr);
                          CHECK(delResp->statusCode() == k200OK);

                          // Login should now fail
                          SendPost(LOGIN_URL, ToString(credentials),
                                   [TEST_CTX](const HttpResponsePtr &reLoginResp) {
                                     REQUIRE(reLoginResp != nullptr);
                                     CHECK(reLoginResp->statusCode() == k401Unauthorized);
                                   });
                        });
           });
}

// Account deletion forbidden: user A cannot delete user B
DROGON_TEST(DeleteAccountForbiddenOtherUser) {
  const auto userA = UniqueUsername("user_a");
  const auto userB = UniqueUsername("user_b");
  auto credsA = MakeCredentials(userA, "password123");
  auto credsB = MakeCredentials(userB, "password123");

  // Register user A
  SendPost(REGISTER_URL, ToString(credsA),
           [TEST_CTX, credsA, credsB, userA, userB](const HttpResponsePtr &regA) {
             REQUIRE(regA != nullptr);

             // Register user B
             SendPost(REGISTER_URL, ToString(credsB),
                      [TEST_CTX, credsA, credsB, userB](const HttpResponsePtr &regB) {
                        REQUIRE(regB != nullptr);

                        // Login as user A
                        SendPost(LOGIN_URL, ToString(credsA),
                                 [TEST_CTX, credsB, userB](const HttpResponsePtr &loginA) {
                                   REQUIRE(loginA != nullptr);
                                   std::string sessionA = GetSessionId(loginA);
                                   REQUIRE(!sessionA.empty());

                                   // User A attempts to delete User B
                                   Json::Value attackBody;
                                   attackBody["username"] = userB;
                                   SendDelete("/api/v1/UserApi/delete", ToString(attackBody), sessionA,
                                              [TEST_CTX, credsB](const HttpResponsePtr &delResp) {
                                                REQUIRE(delResp != nullptr);
                                                CHECK(delResp->statusCode() == k403Forbidden);

                                                // User B must still exist
                                                SendPost(LOGIN_URL, ToString(credsB),
                                                         [TEST_CTX](const HttpResponsePtr &loginB) {
                                                           REQUIRE(loginB != nullptr);
                                                           CHECK(loginB->statusCode() == k200OK);
                                                         });
                                              });
                                 });
                      });
           });
}

// Account deletion unauthorized when no session and no credentials
DROGON_TEST(DeleteAccountUnauthorizedNoAuth) {
  SendDelete("/api/v1/UserApi/delete", "", "",
             [TEST_CTX](const HttpResponsePtr &response) {
               REQUIRE(response != nullptr);
               CHECK(response->statusCode() == k401Unauthorized);
             });
}

// Account deletion fails with incorrect password
DROGON_TEST(DeleteAccountIncorrectPassword) {
  const auto username = UniqueUsername("del_wrong_pw");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, username](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);

             auto wrongCreds = MakeCredentials(username, "wrong_pw");
             SendDelete("/api/v1/UserApi/delete", ToString(wrongCreds), "",
                        [TEST_CTX](const HttpResponsePtr &response) {
                          REQUIRE(response != nullptr);
                          CHECK(response->statusCode() == k401Unauthorized);
                        });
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

// Change username using active session
DROGON_TEST(ChangeUsernameWithSession) {
  const auto oldUsername = UniqueUsername("chg_user");
  const auto newUsername = UniqueUsername("new_chg_user");
  auto credentials = MakeCredentials(oldUsername, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, oldUsername, newUsername](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, oldUsername, newUsername](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        Json::Value changeBody;
                        changeBody["new_username"] = newUsername;

                        SendPut("/api/v1/UserApi/change-username", ToString(changeBody), sessionId,
                                [TEST_CTX, sessionId, oldUsername, newUsername](const HttpResponsePtr &chgResp) {
                                  REQUIRE(chgResp != nullptr);
                                  CHECK(chgResp->statusCode() == k200OK);

                                  auto json = chgResp->getJsonObject();
                                  REQUIRE(json != nullptr);
                                  CHECK((*json)["username"].asString() == newUsername);

                                  // Check /auth/me reflects the new username
                                  SendGet("/api/v1/UserApi/auth/me", sessionId,
                                          [TEST_CTX, oldUsername, newUsername](const HttpResponsePtr &meResp) {
                                            REQUIRE(meResp != nullptr);
                                            CHECK(meResp->statusCode() == k200OK);
                                            auto meJson = meResp->getJsonObject();
                                            REQUIRE(meJson != nullptr);
                                            CHECK((*meJson)["username"].asString() == newUsername);

                                            // Old username login fails
                                            auto oldCreds = MakeCredentials(oldUsername, "password123");
                                            SendPost(LOGIN_URL, ToString(oldCreds),
                                                     [TEST_CTX, newUsername](const HttpResponsePtr &oldLoginResp) {
                                                       REQUIRE(oldLoginResp != nullptr);
                                                       CHECK(oldLoginResp->statusCode() == k401Unauthorized);

                                                       // New username login succeeds
                                                       auto newCreds = MakeCredentials(newUsername, "password123");
                                                       SendPost(LOGIN_URL, ToString(newCreds),
                                                                [TEST_CTX](const HttpResponsePtr &newLoginResp) {
                                                                  REQUIRE(newLoginResp != nullptr);
                                                                  CHECK(newLoginResp->statusCode() == k200OK);
                                                                });
                                                     });
                                          });
                                });
                      });
           });
}

// Changing to an already-taken username returns 409 Conflict
DROGON_TEST(ChangeUsernameConflict) {
  const auto user1 = UniqueUsername("user1_conflict");
  const auto user2 = UniqueUsername("user2_conflict");
  auto creds1 = MakeCredentials(user1, "password123");
  auto creds2 = MakeCredentials(user2, "password123");

  SendPost(REGISTER_URL, ToString(creds1),
           [TEST_CTX, creds1, creds2, user2](const HttpResponsePtr &reg1) {
             REQUIRE(reg1 != nullptr);
             REQUIRE(reg1->statusCode() == k201Created);

             SendPost(REGISTER_URL, ToString(creds2),
                      [TEST_CTX, creds1, user2](const HttpResponsePtr &reg2) {
                        REQUIRE(reg2 != nullptr);
                        REQUIRE(reg2->statusCode() == k201Created);

                        SendPost(LOGIN_URL, ToString(creds1),
                                 [TEST_CTX, user2](const HttpResponsePtr &loginResp) {
                                   REQUIRE(loginResp != nullptr);
                                   std::string sessionId = GetSessionId(loginResp);
                                   REQUIRE(!sessionId.empty());

                                   Json::Value changeBody;
                                   changeBody["new_username"] = user2;

                                   SendPut("/api/v1/UserApi/change-username", ToString(changeBody), sessionId,
                                           [TEST_CTX](const HttpResponsePtr &chgResp) {
                                             REQUIRE(chgResp != nullptr);
                                             CHECK(chgResp->statusCode() == k409Conflict);
                                           });
                                 });
                      });
           });
}

// Change username without session by providing credentials
DROGON_TEST(ChangeUsernameWithCredentials) {
  const auto oldUsername = UniqueUsername("creds_user");
  const auto newUsername = UniqueUsername("creds_user_new");
  auto credentials = MakeCredentials(oldUsername, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, oldUsername, newUsername](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             Json::Value body;
             body["username"] = oldUsername;
             body["password"] = "password123";
             body["new_username"] = newUsername;

             SendPut("/api/v1/UserApi/username", ToString(body), "",
                     [TEST_CTX, newUsername](const HttpResponsePtr &chgResp) {
                       REQUIRE(chgResp != nullptr);
                       CHECK(chgResp->statusCode() == k200OK);

                       auto newCreds = MakeCredentials(newUsername, "password123");
                       SendPost(LOGIN_URL, ToString(newCreds),
                                [TEST_CTX](const HttpResponsePtr &loginResp) {
                                  REQUIRE(loginResp != nullptr);
                                  CHECK(loginResp->statusCode() == k200OK);
                                });
                     });
           });
}

// Change password using session
DROGON_TEST(ChangePasswordWithSession) {
  const auto username = UniqueUsername("pw_user");
  auto credentials = MakeCredentials(username, "oldPassword123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, username](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, username](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        Json::Value changeBody;
                        changeBody["current_password"] = "oldPassword123";
                        changeBody["new_password"] = "newPassword456";

                        SendPut("/api/v1/UserApi/change-password", ToString(changeBody), sessionId,
                                [TEST_CTX, username](const HttpResponsePtr &chgResp) {
                                  REQUIRE(chgResp != nullptr);
                                  CHECK(chgResp->statusCode() == k200OK);

                                  // Old password fails
                                  auto oldCreds = MakeCredentials(username, "oldPassword123");
                                  SendPost(LOGIN_URL, ToString(oldCreds),
                                           [TEST_CTX, username](const HttpResponsePtr &oldLoginResp) {
                                             REQUIRE(oldLoginResp != nullptr);
                                             CHECK(oldLoginResp->statusCode() == k401Unauthorized);

                                             // New password succeeds
                                             auto newCreds = MakeCredentials(username, "newPassword456");
                                             SendPost(LOGIN_URL, ToString(newCreds),
                                                      [TEST_CTX](const HttpResponsePtr &newLoginResp) {
                                                        REQUIRE(newLoginResp != nullptr);
                                                        CHECK(newLoginResp->statusCode() == k200OK);
                                                      });
                                           });
                                });
                      });
           });
}

// Change password fails with incorrect current password
DROGON_TEST(ChangePasswordWrongCurrentPassword) {
  const auto username = UniqueUsername("pw_wrong_user");
  auto credentials = MakeCredentials(username, "oldPassword123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        Json::Value changeBody;
                        changeBody["current_password"] = "completely_wrong";
                        changeBody["new_password"] = "newPassword456";

                        SendPut("/api/v1/UserApi/change-password", ToString(changeBody), sessionId,
                                [TEST_CTX](const HttpResponsePtr &chgResp) {
                                  REQUIRE(chgResp != nullptr);
                                  CHECK(chgResp->statusCode() == k401Unauthorized);
                                });
                      });
           });
}

// Change organization and account type
DROGON_TEST(ChangeOrganizationAndAccountType) {
  const auto username = UniqueUsername("org_user");
  auto credentials = MakeCredentials(username, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        Json::Value orgBody;
                        orgBody["organization"] = "SuperGym";

                        SendPut("/api/v1/UserApi/organization", ToString(orgBody), sessionId,
                                [TEST_CTX, sessionId](const HttpResponsePtr &orgResp) {
                                  REQUIRE(orgResp != nullptr);
                                  CHECK(orgResp->statusCode() == k200OK);

                                  Json::Value typeBody;
                                  typeBody["account_type"] = "gym";

                                  SendPut("/api/v1/UserApi/account-type", ToString(typeBody), sessionId,
                                          [TEST_CTX, sessionId](const HttpResponsePtr &typeResp) {
                                            REQUIRE(typeResp != nullptr);
                                            CHECK(typeResp->statusCode() == k200OK);

                                            SendGet("/api/v1/UserApi/auth/me", sessionId,
                                                    [TEST_CTX](const HttpResponsePtr &meResp) {
                                                      REQUIRE(meResp != nullptr);
                                                      CHECK(meResp->statusCode() == k200OK);

                                                      auto meJson = meResp->getJsonObject();
                                                      REQUIRE(meJson != nullptr);
                                                      CHECK((*meJson)["organization"].asString() == "SuperGym");
                                                      CHECK((*meJson)["type"].asInt() == 1);
                                                    });
                                          });
                                });
                      });
           });
}

// Update multiple account fields via /update endpoint
DROGON_TEST(UpdateAccountMultipleFields) {
  const auto oldUsername = UniqueUsername("multi_user");
  const auto newUsername = UniqueUsername("multi_user_updated");
  auto credentials = MakeCredentials(oldUsername, "password123");

  SendPost(REGISTER_URL, ToString(credentials),
           [TEST_CTX, credentials, newUsername](const HttpResponsePtr &regResp) {
             REQUIRE(regResp != nullptr);
             REQUIRE(regResp->statusCode() == k201Created);

             SendPost(LOGIN_URL, ToString(credentials),
                      [TEST_CTX, newUsername](const HttpResponsePtr &loginResp) {
                        REQUIRE(loginResp != nullptr);
                        std::string sessionId = GetSessionId(loginResp);
                        REQUIRE(!sessionId.empty());

                        Json::Value updateBody;
                        updateBody["new_username"] = newUsername;
                        updateBody["organization"] = "FitGym Multi";
                        updateBody["account_type"] = "gym";

                        SendPut("/api/v1/UserApi/update", ToString(updateBody), sessionId,
                                [TEST_CTX, sessionId, newUsername](const HttpResponsePtr &updResp) {
                                  REQUIRE(updResp != nullptr);
                                  CHECK(updResp->statusCode() == k200OK);

                                  auto updJson = updResp->getJsonObject();
                                  REQUIRE(updJson != nullptr);
                                  CHECK((*updJson)["username"].asString() == newUsername);
                                  CHECK((*updJson)["organization"].asString() == "FitGym Multi");
                                  CHECK((*updJson)["type"].asInt() == 1);

                                  SendGet("/api/v1/UserApi/auth/me", sessionId,
                                          [TEST_CTX, newUsername](const HttpResponsePtr &meResp) {
                                            REQUIRE(meResp != nullptr);
                                            CHECK(meResp->statusCode() == k200OK);

                                            auto meJson = meResp->getJsonObject();
                                            REQUIRE(meJson != nullptr);
                                            CHECK((*meJson)["username"].asString() == newUsername);
                                            CHECK((*meJson)["organization"].asString() == "FitGym Multi");
                                            CHECK((*meJson)["type"].asInt() == 1);
                                          });
                                });
                      });
           });
}

int main(int argc, char **argv) {
  std::promise<void> started;
  auto ready = started.get_future();

  std::thread eventLoop([&started] {
    if (!IsPortInUse(8080)) {
      std::filesystem::path configPath = "config.json";
      for (int i = 0; i < 5; ++i) {
        if (std::filesystem::exists(configPath)) {
          drogon::app().loadConfigFile(configPath.string());
          break;
        }
        configPath = "../" / configPath;
      }
      drogon::app()
          .enableSession(1200, drogon::Cookie::SameSite::kLax)
          .setLogLevel(trantor::Logger::kWarn)
          .addListener("127.0.0.1", 8080);
    }

    drogon::app().getLoop()->queueInLoop([&started] { started.set_value(); });

    drogon::app().run();
  });

  ready.get();

  const int status = drogon::test::run(argc, argv);

  drogon::app().getLoop()->queueInLoop([] { drogon::app().quit(); });

  eventLoop.join();

  return status;
}
