#ifndef FITTRACK_MODULECONTROLLER_H
#define FITTRACK_MODULECONTROLLER_H

#include <QNetworkAccessManager>

#include "AccountModule.h"

class ModuleController {
private:
  QNetworkAccessManager* _qnam = nullptr;
  AccountModule* _accountModule = nullptr;

public:
  ModuleController();

  ~ModuleController();

  [[nodiscard]] QNetworkAccessManager* qnam() const { return _qnam; }
  [[nodiscard]] AccountModule* accountModule() const { return _accountModule; }
};

#endif // FITTRACK_MODULECONTROLLER_H
