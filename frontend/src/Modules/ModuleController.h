#ifndef FITTRACK_MODULECONTROLLER_H
#define FITTRACK_MODULECONTROLLER_H

#include <QNetworkAccessManager>

#include "AccountModule.h"
#include "EquipmentModule.h"
#include "ResourceModule.h"
#include "WorkoutPlanModule.h"

class ModuleController {
private:
  QNetworkAccessManager* _qnam = nullptr;
  AccountModule* _accountModule = nullptr;
  EquipmentModule* _equipmentModule = nullptr;
  ResourceModule* _resourceModule = nullptr;
  WorkoutPlanModule* _workoutPlanModule = nullptr;

public:
  ModuleController();

  ~ModuleController();

  [[nodiscard]] QNetworkAccessManager* qnam() const { return _qnam; }
  [[nodiscard]] AccountModule* accountModule() const { return _accountModule; }
  [[nodiscard]] EquipmentModule* equipmentModule() const { return _equipmentModule; }
  [[nodiscard]] ResourceModule* resourceModule() const { return _resourceModule; }
  [[nodiscard]] WorkoutPlanModule* workoutPlanModule() const { return _workoutPlanModule; }
};

#endif // FITTRACK_MODULECONTROLLER_H
