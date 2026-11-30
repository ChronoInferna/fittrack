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

  void LoadEquipmentData(const User& user);
  void SendEquipmentData() const;

  std::map<EquipmentType, Equipment> GetEquipmentData() { return _equipmentData; }

  void SetEquipmentDataMap(std::map<EquipmentType, Equipment> map);
  void SetEquipmentData(Equipment data);
  void EraseEquipmentData(EquipmentType type);

  ///Erases state for the next user
  void EraseAllData();
};

#endif // FITTRACK_EQUIPMENTMODULE_H
