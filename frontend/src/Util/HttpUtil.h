//
// Created by dougl on 10/15/2026.
//

#ifndef FITTRACK_HTTPUTIL_H
#define FITTRACK_HTTPUTIL_H

#include <map>

#include <QJsonObject>
#include <QNetworkRequest>
#include <QUrl>
#include <QVariant>

QJsonObject MapToJson(std::map<QString, QVariant> in);

QUrl GetHost();

#endif // FITTRACK_HTTPUTIL_H
