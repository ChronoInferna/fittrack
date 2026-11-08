//
// Created by dougl on 11/8/2026.
//

#include "EquipmentModule.h"

EquipmentModule::EquipmentModule() {
  _equipmentData = std::map<EquipmentType, Equipment>();
}

void EquipmentModule::LoadEquipmentData(User user) {
  //TODO fetch from the server
}

void EquipmentModule::SetEquipmentData(Equipment data) {
  const auto t = data.GetType();

  _equipmentData.insert_or_assign(t, data);
}

void EquipmentModule::EraseEquipmentData(EquipmentType type) {
  _equipmentData.erase(type);
}