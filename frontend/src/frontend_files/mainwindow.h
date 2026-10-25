#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <optional>

#include <QMainWindow>

#include "../../../shared/src/Enums.h"
#include "../Modules/ModuleController.h"
#include "../UI/MainPage/MainPageWidget.h"
#include "loginwindow.h"
#include "user_registration.h"

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

  void ShowUserRegistrationWindow(std::optional<AccountType> type = std::nullopt) const;

  [[nodiscard]] MainPageWidget* mainPage() const { return _mainPage; }
  [[nodiscard]] LoginWindow* loginWindow() const { return _loginWindow; }
  [[nodiscard]] User_Registration* userRegistrationWindow() const { return _userRegistrationWindow; }

public slots:
  void profileTButton_click();
  void SignUpButton_clicked();

private:
  MainPageWidget* _mainPage;

  LoginWindow* _loginWindow;
  User_Registration* _userRegistrationWindow;
};

#endif // MAINWINDOW_H
