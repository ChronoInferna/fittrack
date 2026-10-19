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

public slots:
  void profileTButton_click();
  void SignUpButton_clicked();

private:
  MainPageWidget* mainPage;

  LoginWindow* loginWindow;
  User_Registration* userRegistrationWindow;

  ModuleController* modules;
};

#endif // MAINWINDOW_H
