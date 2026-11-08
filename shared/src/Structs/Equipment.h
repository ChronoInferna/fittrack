#ifndef FITTRACK_EQUIPMENT_H
#define FITTRACK_EQUIPMENT_H

#include "../Enums.h"

///Class representing equipment data
class Equipment {

  ///The equipment type
  EquipmentType _type;

  ///The amount of this type
  int _count;

public:

  Equipment(const EquipmentType type, const int count) : _type(type), _count(count) {}
  Equipment(const Equipment& equ) = default;

  [[nodiscard]] EquipmentType GetType() const { return _type; }
  [[nodiscard]] int GetCount() const { return _count; }

  void SetType(const EquipmentType type)  { _type = type; }
  void SetCount(const int count)  { _count = count; }

};

#endif // FITTRACK_EQUIPMENT_H
