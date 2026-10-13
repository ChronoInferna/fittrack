#include <drogon/drogon.h>
#include <pqxx/pqxx>

int main() {
  drogon::app()
      .registerHandler(
          "/",
          [](const drogon::HttpRequestPtr &,
             std::function<void(const drogon::HttpResponsePtr &)> &&callback) {
            auto response = drogon::HttpResponse::newHttpResponse();

            response->setBody("Hello from C++");

            callback(std::move(response));
          })
      .addListener("0.0.0.0", 8080)
      .run();
}
