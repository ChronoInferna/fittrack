#ifndef FITTRACK_USER_H
#define FITTRACK_USER_H

#include <optional>
#include <string>
#include <utility>

#include "../Enums.h"

/// Class representing a user account
class User {
  /// The user's username
  std::string _username;

  /// The user's password
  std::string _password;

  /// The user's organization name, if a gym account. If a user account, this
  /// will be empty.
  std::optional<std::string> _organization;

  /// The account's type
  AccountType _type = AccountType::user;

public:
  User() = default;

  User(std::string username, std::string password, std::string organization,
       const AccountType type) {
    _username = std::move(username);
    _password = std::move(password);
    _organization = std::move(organization);
    _type = type;
  }

  std::string GetUsername() const { return _username; }
  std::string GetPassword() const { return _password; }
  std::string GetOrganization() const {
    if (_organization) {
      return _organization.value();
    } else {
      return "";
    }
  }
  [[nodiscard]] AccountType const GetType() const { return _type; }

  void SetUsername(std::string username) { _username = std::move(username); }
  void SetPassword(std::string password) { _password = std::move(password); }
  void SetOrganization(std::string organization) {
    _organization = std::move(organization);
  }
  void SetType(const AccountType type) { _type = type; }
};

#endif // FITTRACK_USER_H
