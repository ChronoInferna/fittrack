#include "ModuleController.h"

ModuleController::ModuleController() {
  qnam = new QNetworkAccessManager();
  accountModule = new AccountModule(qnam);
}