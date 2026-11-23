#include <drogon/drogon.h>
#include <filesystem>

#include "Api/User/UserApi.hpp"
#include "Util/RequestLogger.h"

int main() {

  drogon::app().setLogPath("./").setLogLevel(trantor::Logger::kWarn).setThreadNum(16);

  std::filesystem::path configPath = "config.json";
  if (!std::filesystem::exists(configPath)) {
    if (std::filesystem::exists("assets/config.json")) {
      configPath = "assets/config.json";
    } else if (std::filesystem::exists("../assets/config.json")) {
      configPath = "../assets/config.json";
    } else if (std::filesystem::exists("../../assets/config.json")) {
      configPath = "../../assets/config.json";
    }
  }

  if (std::filesystem::exists(configPath)) {
    drogon::app().loadConfigFile(std::filesystem::absolute(configPath).string());
  }

  std::cout << "Loading config from: " << configPath.string() << std::endl;

  // Locate SSL certificate and private key files
  std::filesystem::path certPath = "server.crt";
  std::filesystem::path keyPath = "server.key";
  if (!std::filesystem::exists(certPath)) {
    if (std::filesystem::exists("assets/server.crt")) {
      certPath = "assets/server.crt";
      keyPath = "assets/server.key";
    } else if (std::filesystem::exists("../assets/server.crt")) {
      certPath = "../assets/server.crt";
      keyPath = "../assets/server.key";
    } else if (std::filesystem::exists("../../assets/server.crt")) {
      certPath = "../../assets/server.crt";
      keyPath = "../../assets/server.key";
    }
  }

  if (std::filesystem::exists(certPath) && std::filesystem::exists(keyPath)) {
    drogon::app().setSSLFiles(std::filesystem::absolute(certPath).string(),
                              std::filesystem::absolute(keyPath).string());
  }

  std::cout << "Loading key from: " << keyPath.string() << std::endl;

  if (std::filesystem::exists("assets/fittrack_frontend.html") &&
      !std::filesystem::exists("fittrack_frontend.html")) {
    drogon::app().setDocumentRoot("assets");
    std::cout << "loading files from assets folder";
  }

  drogon::app()
      .enableSession(1200, drogon::Cookie::SameSite::kLax)
      .setStaticFileHeaders({// Sets headers required to load wasm code.
                             {"Cross-Origin-Opener-Policy", "same-origin"},
                             {"Cross-Origin-Embedder-Policy", "require-corp"},
                             {"Cross-Origin-Resource-Policy", "cross-origin"}})
      //.registerPreRoutingAdvice(RequestLogger)
      .run();
}
