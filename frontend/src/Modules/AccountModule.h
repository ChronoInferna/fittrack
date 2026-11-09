#ifndef FITTRACK_ACCOUNTMODULE_H
#define FITTRACK_ACCOUNTMODULE_H

#include <optional>

#include <QString>
#include <QNetworkAccessManager>

#include "../../../shared/src/Structs/User.h"

class AccountModule {
  std::optional<User> currentUser;
  //TODO User key. This may just be a browser cookie

public:
  void AttemptLogIn(const User& user);
  void LogIn(User user); //TODO User key
  void LogOut();

  void DummyLogin();

  void AttemptSignUp(const User& user);

  std::optional<User> GetCurrentUser() {return currentUser;}
};

#endif // FITTRACK_ACCOUNTMODULE_H
