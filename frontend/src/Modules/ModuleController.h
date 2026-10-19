//
// Created by dougl on 10/15/2026.
//

#ifndef FITTRACK_MODULECONTROLLER_H
#define FITTRACK_MODULECONTROLLER_H

#include <QNetworkAccessManager>

#include "AccountModule.h"

class ModuleController {
public:
  QNetworkAccessManager* qnam = nullptr;

  AccountModule* accountModule = nullptr;

  ModuleController();
};

#endif // FITTRACK_MODULECONTROLLER_H
