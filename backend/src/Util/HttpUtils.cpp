//
// Created by dougl on 10/25/2026.
//

#include "HttpUtils.h"

void SetCodeAndHeaders(const HttpResponsePtr &res, const HttpRequestPtr &req,
                std::function<void(const HttpResponsePtr &)> &callback,
                HttpStatusCode code) {
  res->setStatusCode(code);
  res->addCorsHeaders(req, {}, true);
  callback(res);
}

// Sends an empty response with the given status code back to the frontend.
void SendStatus(const HttpRequestPtr &req,
                std::function<void(const HttpResponsePtr &)> &callback,
                HttpStatusCode code) {
  HttpResponsePtr response = HttpResponse::newHttpResponse();
  response->setStatusCode(code);
  response->addCorsHeaders(req, {}, true);
  callback(response);
}