#include "DataTypeUtil.h"

std::string EquipmentTypeToFriendlyName(const EquipmentType type) {
  switch (type) {
  case none: return "None";
  case barbell: return "Barbell";
  case band: return "Band";
  case bosuBall: return "Bosu Ball";
  case cable: return "Cable";
  case dumbbell: return "Dumbbell";
  case ellipticalMachine: return "Elliptical Machine";
  case ezBarbell: return "Ez Barbell";
  case hammer: return "Hammer";
  case kettlebell: return "Kettlebell";
  case leverageMachine: return "Leverage Machine";
  case medicineBall: return "Medicine Ball";
  case olympicBarbell: return "Olympic Barbell";
  case resistanceBand: return "Resistance Band";
  case roller: return "Roller";
  case rope: return "Rope";
  case skiErgometer: return "Ski Ergometer";
  case sledMachine: return "Sled Machine";
  case smithMachine: return "Smith Machine";
  case stabilityBall: return "Stability Ball";
  case stationaryBike: return "Stationary Bike";
  case stepmillMachine: return "Stepmill Machine";
  case tire: return "Tire";
  case trapBar: return "Trap Barbell";
  case upperBodyErgometer: return "Upper Body Ergometer";
  case weight: return "Weight";
  case wheelRoller: return "Wheel Roller";
  default: return "Unknown"; //Just in case.
  }
}