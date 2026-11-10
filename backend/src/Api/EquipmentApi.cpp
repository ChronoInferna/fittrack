
#include "EquipmentApi.hpp"

#include <charconv>
#include <functional>
#include <optional>
#include <spanstream>
#include <string>

#include "../../../shared/src/Structs/Equipment.h"
#include "../Util/DataTypeUtil.h"
#include "../Util/HttpUtils.h"
#include "../Util/JsonUtil.h"

namespace {

// Reads the request body as a JSON object.
// Gives nothing if the body isn't a JSON object.
std::optional<Json::Value> ParseJson(const HttpRequestPtr &req) {
    Json::CharReaderBuilder builder;
    Json::Value json;
    std::string errors;

    std::ispanstream stream(req->body());

    if (!Json::parseFromStream(builder, stream, &json, &errors)) {
        return std::nullopt;
    }

    if (!json.isObject()) {
        return std::nullopt;
    }

    return json;
}

// Filters out equipment types that are not in the enum,
// returning an empty string for those.
std::string DBNameFromNumber(const int type) {
    if (type <= none || type > wheelRoller) {
        return "";
    }

    EquipmentType equipmentType = static_cast<EquipmentType>(type);
    return EquipmentTypeToDBName(equipmentType);
}

// Same, for the type in a request body.
std::string DBNameFromJson(const Json::Value &type) {
    if (type.isInt()) {
        return DBNameFromNumber(type.asInt());
    }
    else {
        return "";
    }
}

// Same, for the type at the end of a URL,
// which might not be a number.
std::string DBNameFromUrl(const std::string &type) {
    int number = 0;

    const char *end = type.data() + type.size();

    const auto result = std::from_chars(
        type.data(), end, number
    );

    if (result.ec != std::errc{}) {
        return "";
    }

    if (result.ptr != end) {
        return "";
    }

    return DBNameFromNumber(number);
}

// Make sure the equipment quantity is correct
// and not negative or zero.
bool IsValidCount(const Json::Value &count) {
    if (!count.isInt()) {
        return false;
    }

    if (count.asInt() <= 0) {
        return false;
    }

    return true;
}

// Gives the id of the gym account with this username.
// If there's no such gym, it sends back 404 (no account)
// or 403 (not a gym) and gives nothing.
std::optional<int> FindGymOrSendError(
    const std::string &username,
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &callback) {

    const auto rows = app().getDbClient()->execSqlSync(
        "SELECT id, account_type FROM users WHERE username = $1",
        username
    );

    if (rows.empty()) {
        SendStatus(req, callback, k404NotFound);
        return std::nullopt;
    }

    if (rows[0]["account_type"].as<std::string>() != "gym") {
        SendStatus(req, callback, k403Forbidden);
        return std::nullopt;
    }

    int gymId = rows[0]["id"].as<int>();
    return gymId;
}

// Sends a successful JSON response back to the frontend.
void SendJson(
    const Json::Value &json,
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &callback) {

    HttpResponsePtr response = HttpResponse::newHttpJsonResponse(json);

    SetCodeAndHeaders(
        response,
        req,
        callback,
        k200OK
    );
}

} // namespace

namespace api::v1 {

// Gets all equipment owned by a gym.
void EquipmentApi::getEquipment(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    std::string username) {

    const auto gymId = FindGymOrSendError(username, req, callback);

    if (!gymId.has_value()) {
        return;
    }

    const auto rows = app().getDbClient()->execSqlSync(
        "SELECT equipment_type, count FROM gym_equipment "
        "WHERE user_id = $1 ORDER BY equipment_type",
        gymId.value()
    );

    Json::Value list(Json::arrayValue);

    for (const auto &row : rows) {
        std::string name = row["equipment_type"].as<std::string>();

        EquipmentType type = DBNameToEquipmentType(name);

        int count = row["count"].as<int>();

        Equipment equipment(type, count);

        Json::Value json = ToJson(equipment);

        list.append(json);
    }

    SendJson(list, req, callback);
}

// Adds equipment to a gym.
// If the gym already owns this type, the counts are added.
void EquipmentApi::addEquipment(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    std::string username) {

    const auto gymId = FindGymOrSendError(username, req, callback);

    if (!gymId.has_value()) {
        return;
    }

    // A body that isn't JSON becomes empty JSON,
    // which fails the checks below.
    Json::Value body;
    auto parsed = ParseJson(req);

    if (parsed.has_value()) {
        body = parsed.value();
    }

    const std::string name = DBNameFromJson(body["type"]);

    if (name.empty()) {
        SendStatus(req, callback, k400BadRequest);
        return;
    }

    if (!IsValidCount(body["count"])) {
        SendStatus(req, callback, k400BadRequest);
        return;
    }

    // If the gym already has this type,
    // the counts are added together.
    const auto rows = app().getDbClient()->execSqlSync(
        "INSERT INTO gym_equipment (user_id, equipment_type, count) "
        "VALUES ($1, $2, $3) "
        "ON CONFLICT (user_id, equipment_type) "
        "DO UPDATE SET count = gym_equipment.count + EXCLUDED.count "
        "RETURNING count",
        gymId.value(),
        name,
        body["count"].asInt()
    );

    const int total = rows[0]["count"].as<int>();

    EquipmentType type = DBNameToEquipmentType(name);

    Equipment equipment(type, total);

    Json::Value json = ToJson(equipment);

    SendJson(json, req, callback);
}

// Updates the quantity of an existing equipment type.
void EquipmentApi::updateEquipment(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    std::string username,
    std::string type) {

    const auto gymId = FindGymOrSendError(username, req, callback);

    if (!gymId.has_value()) {
        return;
    }

    Json::Value body;
    auto parsed = ParseJson(req);

    if (parsed.has_value()) {
        body = parsed.value();
    }

    const std::string name = DBNameFromUrl(type);

    if (name.empty()) {
        SendStatus(req, callback, k400BadRequest);
        return;
    }

    if (!IsValidCount(body["count"])) {
        SendStatus(req, callback, k400BadRequest);
        return;
    }

    const int count = body["count"].asInt();

    const auto result = app().getDbClient()->execSqlSync(
        "UPDATE gym_equipment SET count = $1 "
        "WHERE user_id = $2 AND equipment_type = $3",
        count,
        gymId.value(),
        name
    );

    // The gym doesn't have this equipment type.
    if (result.affectedRows() == 0) {
        SendStatus(req, callback, k404NotFound);
        return;
    }

    EquipmentType equipmentType = DBNameToEquipmentType(name);

    Equipment equipment(equipmentType, count);

    Json::Value json = ToJson(equipment);

    SendJson(json, req, callback);
}

// Removes an equipment type from a gym.
void EquipmentApi::removeEquipment(
    const HttpRequestPtr &req,
    std::function<void(const HttpResponsePtr &)> &&callback,
    std::string username,
    std::string type) {

    const auto gymId = FindGymOrSendError(username, req, callback);

    if (!gymId.has_value()) {
        return;
    }

    const std::string name = DBNameFromUrl(type);

    if (name.empty()) {
        SendStatus(req, callback, k400BadRequest);
        return;
    }

    const auto result = app().getDbClient()->execSqlSync(
        "DELETE FROM gym_equipment "
        "WHERE user_id = $1 AND equipment_type = $2",
        gymId.value(),
        name
    );

    // The gym doesn't have this equipment type.
    if (result.affectedRows() == 0) {
        SendStatus(req, callback, k404NotFound);
        return;
    }

    SendStatus(req, callback, k204NoContent);
}

} // namespace api::v1
