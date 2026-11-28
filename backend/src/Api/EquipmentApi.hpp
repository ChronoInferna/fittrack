#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace api::v1 {

/// The equipment list on a gym account's Equipment page.
/// The list is sent as
/// {"equipment": [{"type": <EquipmentType number>, "amount": <number>}, ...]}.
class EquipmentApi : public HttpController<EquipmentApi> {

public:
  // Options lets browsers call these routes when the page is on another origin.
  METHOD_LIST_BEGIN
  METHOD_ADD(EquipmentApi::getEquipment, "/{1}", Get, Options);
  METHOD_ADD(EquipmentApi::saveEquipment, "/{1}", Post, Options);
  METHOD_LIST_END

  /// Gets the gym's whole list.
  void getEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username);

  /// Replaces the gym's whole list with the one in the body.
  /// An empty list removes everything.
  void saveEquipment(
      const HttpRequestPtr &req,
      std::function<void(const HttpResponsePtr &)> &&callback,
      std::string username);
};

} // namespace api::v1
