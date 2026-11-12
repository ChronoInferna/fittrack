#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

/// The equipment list on a gym account's Equipment page.
/// Equipment is sent as {"type": <EquipmentType number>, "count": <number>}.
class EquipmentApi : public HttpController<EquipmentApi> {

public:
  // Options lets browsers call these routes when the page is on another origin.
  METHOD_LIST_BEGIN
  METHOD_ADD(EquipmentApi::getEquipment, "/{1}", Get, Options);
  METHOD_ADD(EquipmentApi::addEquipment, "/{1}", Post, Options);
  METHOD_ADD(EquipmentApi::updateEquipment, "/{1}/{2}", Put, Options);
  METHOD_ADD(EquipmentApi::removeEquipment, "/{1}/{2}", Delete, Options);
  METHOD_LIST_END

  /// Gets everything in the gym's list.
  void getEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username);

  /// Adds to the list. If the type is already listed, the counts are added.
  void addEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username);

  /// Changes the count of a type in the list. The body is {"count": <number>}.
  void updateEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username,
      std::string type);

  /// Removes a type from the list.
  void removeEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username,
      std::string type);
};

} // namespace api::v1
