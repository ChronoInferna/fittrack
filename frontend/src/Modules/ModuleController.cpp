#include "ModuleController.h"

ModuleController::ModuleController() {
  _qnam = new QNetworkAccessManager();
  _accountModule = new AccountModule();
  _equipmentModule = new EquipmentModule();
  _resourceModule = new ResourceModule();
}

ModuleController::~ModuleController() {
  delete _qnam;
  delete _accountModule;
  delete _equipmentModule;
  delete _resourceModule;
}