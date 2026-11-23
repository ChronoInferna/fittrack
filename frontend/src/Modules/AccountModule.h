#ifndef FITTRACK_ACCOUNTMODULE_H
#define FITTRACK_ACCOUNTMODULE_H

#include <optional>

#include <QString>
#include <QNetworkAccessManager>

#include "../../../shared/src/Structs/User.h"

class AccountModule {
  std::optional<User> currentUser = std::nullopt;

public:
  void AttemptLogIn(const User& user);
  void LogIn(User user);
  void LogOut();

  void DummyLogin();

  void AttemptSignUp(const User& user);

  std::optional<User> GetCurrentUser() {return currentUser;}

  void ChangePassword(const std::string& newPassword);
  void ChangeOrganization(const std::string& newOrganization);
  void DeleteAccount();
};

#endif // FITTRACK_ACCOUNTMODULE_H
