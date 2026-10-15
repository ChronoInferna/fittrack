#ifndef USER_REGISTRATION_H
#define USER_REGISTRATION_H

#include <QDialog>

namespace Ui {
class User_Registration;
}

class User_Registration : public QDialog {
  Q_OBJECT

public:
  explicit User_Registration(QWidget *parent = nullptr);
  ~User_Registration();
  std::vector<QString> registrationbutton_click();
  void cancelbutton_click();

private:
  Ui::User_Registration *ui;
};

#endif // USER_REGISTRATION_H
