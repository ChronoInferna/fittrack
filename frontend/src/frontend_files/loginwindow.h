#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include <QMainWindow>

QT_BEGIN_NAMESPACE
namespace Ui {
class LoginWindow;
}
QT_END_NAMESPACE

class LoginWindow : public QDialog {
  Q_OBJECT

public:
  explicit LoginWindow(QWidget *parent = nullptr);
  ~LoginWindow() override;

  void loginButton_click();
  void cancelButton_click();
  void user_signupButton_click();
  void gym_signupButton_click();
  void EditFields();

  void HideErrors();
  void ShowLogInError();
  void ShowGeneralError();
  void ClearFields();

private:
  Ui::LoginWindow *ui;
  QWidget* parent;
};
#endif // LOGINWINDOW_H
