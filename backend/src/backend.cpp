#include <drogon/drogon.h>

int main() {
  drogon::app()
      .loadConfigFile("config.json")
      .setLogPath("./")
      .setLogLevel(trantor::Logger::kWarn)
      .addListener("127.0.0.1", 8080)
      .setThreadNum(16)
      .run();
}
