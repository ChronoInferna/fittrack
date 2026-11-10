#include "DataTypeUtil.h"

#include <map>

namespace {

// These are the labels the exercise dataset uses, so a gym's equipment can be
// matched against its exercises.
const std::map<EquipmentType, std::string> dbNames = {
    {band, "band"},
    {barbell, "barbell"},
    {bosuBall, "bosu ball"},
    {cable, "cable"},
    {dumbbell, "dumbbell"},
    {ellipticalMachine, "elliptical machine"},
    {ezBarbell, "ez barbell"},
    {hammer, "hammer"},
    {kettlebell, "kettlebell"},
    {leverageMachine, "leverage machine"},
    {medicineBall, "medicine ball"},
    {olympicBarbell, "olympic barbell"},
    {resistanceBand, "resistance band"},
    {roller, "roller"},
    {rope, "rope"},
    {skiErgometer, "skierg machine"},
    {sledMachine, "sled machine"},
    {smithMachine, "smith machine"},
    {stabilityBall, "stability ball"},
    {stationaryBike, "stationary bike"},
    {stepmillMachine, "stepmill machine"},
    {tire, "tire"},
    {trapBar, "trap bar"},
    {upperBodyErgometer, "upper body ergometer"},
    {weight, "weighted"},
    {wheelRoller, "wheel roller"},
};

} // namespace

EquipmentType DBNameToEquipmentType(const std::string& name) {
  for (const auto &[type, dbName] : dbNames) {
    if (dbName == name) {
      return type;
    }
  }
  return none;
}

std::string EquipmentTypeToDBName(const EquipmentType type) {
  const auto it = dbNames.find(type);
  return it == dbNames.end() ? "" : it->second;
}
