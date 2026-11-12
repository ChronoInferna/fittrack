#ifndef FITTRACK_DATATYPEUTIL_H
#define FITTRACK_DATATYPEUTIL_H

#include <string>

#include "../../../shared/src/Enums.h"

///Converts internal DB name to enum. Anything that isn't equipment a gym can
///own, like "body weight", gives EquipmentType::none.
EquipmentType DBNameToEquipmentType(const std::string& name);

///Converts enum to internal DB name. EquipmentType::none gives an empty string.
std::string EquipmentTypeToDBName(EquipmentType type);

#endif // FITTRACK_DATATYPEUTIL_H
