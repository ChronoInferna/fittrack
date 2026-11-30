#ifndef USER_REGISTRATION_H
#define USER_REGISTRATION_H

#include <QDialog>

#include "../../../shared/src/Enums.h"

namespace Ui {
class User_Registration;
}

class User_Registration : public QDialog {
  Q_OBJECT

public:
  explicit User_Registration(QWidget *parent = nullptr);
  ~User_Registration();
  void registrationbutton_click();
  void cancelbutton_click();

  void SetCurrentAccountType(AccountType accountType);

  void HideErrors();
  void ShowUsernameAlreadyExists();
  void ShowPasswordsAreNotTheSame();
  void ShowGeneralError();
  void ClearFields();

public slots:
  void UserButton_clicked();
  void GymButton_clicked();
  void EditFields();

private:
  Ui::User_Registration *ui;
  AccountType currentAccountType;
};

#endif // USER_REGISTRATION_H
