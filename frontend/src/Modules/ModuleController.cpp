#include "ModuleController.h"

ModuleController::ModuleController() {
  _qnam = new QNetworkAccessManager();
  _accountModule = new AccountModule();
}

ModuleController::~ModuleController() {
  delete _qnam;
  delete _accountModule;
}