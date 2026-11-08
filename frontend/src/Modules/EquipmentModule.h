//
// Created by dougl on 11/8/2026.
//

#ifndef FITTRACK_EQUIPMENTMODULE_H
#define FITTRACK_EQUIPMENTMODULE_H

#include <map>

#include "../../../shared/src/Enums.h"
#include "../../../shared/src/Structs/Equipment.h"
#include "../../../shared/src/Structs/User.h"

class EquipmentModule {
  std::map<EquipmentType, Equipment> _equipmentData;
public:
  EquipmentModule();

  void LoadEquipmentData(User user); //This should require authorization

  std::map<EquipmentType, Equipment> GetEquipmentData() { return _equipmentData; }

  void SetEquipmentData(Equipment data);
  void EraseEquipmentData(EquipmentType type);
};

#endif // FITTRACK_EQUIPMENTMODULE_H
