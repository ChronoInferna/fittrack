#include <drogon/drogon.h>

#include "Api/UserApi.hpp"
#include "Util/RequestLogger.h"

int main() {
  drogon::app()
      .loadConfigFile("config.json")
      .enableSession(1200, drogon::Cookie::SameSite::kLax)
      .setStaticFileHeaders({// Sets headers required to load wasm code.
                             {"Cross-Origin-Opener-Policy", "same-origin"},
                             {"Cross-Origin-Embedder-Policy", "require-corp"},
                             {"Cross-Origin-Resource-Policy", "cross-origin"}})
      .setLogPath("./")
      .setLogLevel(trantor::Logger::kWarn)
      .addListener("127.0.0.1", 8080)
      //.addListener("192.168.1.110", 8080)
      //.registerPreRoutingAdvice(RequestLogger)
      .setThreadNum(16)
      .run();
}
