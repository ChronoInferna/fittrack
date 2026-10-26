//
// Created by dougl on 10/25/2026.
//

#ifndef FITTRACK_HTTPUTILS_H
#define FITTRACK_HTTPUTILS_H

#include <drogon/drogon.h>
using namespace drogon;

void SetCodeAndHeaders(const HttpResponsePtr &res, const HttpRequestPtr &req,
              std::function<void(const HttpResponsePtr &)> &callback,
              HttpStatusCode code);

void SendStatus(const HttpRequestPtr &req,
              std::function<void(const HttpResponsePtr &)> &callback,
              HttpStatusCode code);
#endif // FITTRACK_HTTPUTILS_H
