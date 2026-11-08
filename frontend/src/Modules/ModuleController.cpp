#include "ModuleController.h"

ModuleController::ModuleController() {
  _qnam = new QNetworkAccessManager();
  _accountModule = new AccountModule();
  _equipmentModule = new EquipmentModule();
}

ModuleController::~ModuleController() {
  delete _qnam;
  delete _accountModule;
  delete _equipmentModule;
}