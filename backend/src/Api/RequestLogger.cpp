//
// Created by dougl on 10/18/2026.
//

#include <drogon/drogon.h>

#include <iostream>

#include "RequestLogger.h"

///Logs http requests
void RequestLogger(const drogon::HttpRequestPtr &req,
                                  drogon::FilterCallback &&stop,
                                  drogon::FilterChainCallback &&pass)
{
  std::cout << req->path() << std::endl;
  pass();
}

