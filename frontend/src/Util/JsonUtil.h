#ifndef FITTRACK_JSONUTIL_H
#define FITTRACK_JSONUTIL_H

#include <vector>
#include <QJsonObject>

#include "../../../shared/src/Structs/User.h"
#include "../../../shared/src/Structs/Equipment.h"
#include "../../../shared/src/Structs/Exercise.h"

User ReadJsonAsUser(QJsonObject json);

QJsonObject ToJson(const User& user);

Equipment ReadJsonAsEquipment(QJsonObject json);

QJsonObject ToJson(Equipment equipment);

std::vector<Equipment> ReadJsonAsEquipmentArray(QJsonObject json);

QJsonObject ToJson(const std::vector<Equipment>& equipment);

std::map<EquipmentType, Equipment> ReadJsonAsEquipmentMap(QJsonObject json);

QJsonObject ToJson(const std::map<EquipmentType, Equipment>& equipment);

std::vector<Exercise> ReadJsonAsExerciseArray(QJsonObject json);

std::vector<Exercise> ReadJsonAsExerciseArray(const QJsonValue& json);

Exercise ReadJsonAsExercise(QJsonObject json);

std::vector<std::string> ReadJsonAsStringArray(const QJsonValue& json);

#endif // FITTRACK_JSONUTIL_H
