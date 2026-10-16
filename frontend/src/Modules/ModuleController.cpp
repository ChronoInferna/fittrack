//
// Created by dougl on 10/15/2026.
//

#include "ModuleController.h"

ModuleController::ModuleController() {
  qnam = new QNetworkAccessManager();
  accountModule = new AccountModule(qnam);
}