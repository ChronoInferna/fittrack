#ifndef FITTRACK_REQUESTLOGGER_H
#define FITTRACK_REQUESTLOGGER_H

#include <drogon/drogon.h>

///Logs Http Requests
void RequestLogger(const drogon::HttpRequestPtr &req, drogon::FilterCallback &&stop, drogon::FilterChainCallback &&pass);

#endif // FITTRACK_REQUESTLOGGER_H
