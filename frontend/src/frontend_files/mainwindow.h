#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <optional>

#include <QMainWindow>

#include "../../../shared/src/Enums.h"
#include "../Modules/ModuleController.h"
#include "../UI/MainPage/MainPageWidget.h"
#include "../UI/MenuBar/menubar.h"
#include "../UI/EquipmentPage/equipmentpage.h"
#include "../UI/HomePage/homepage.h"
#include "../UI/AccountPage/account_page.h"
#include "../UI/ResumeWorkout/resumeworkout.h"
#include "../UI/CreateWorkout/create_workout_page.h"
#include "../UI/MenuEnum.h"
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
  [[nodiscard]] EquipmentPage* equipmentPage() const { return _equipmentPage; }
  [[nodiscard]] HomePage* homePage() const { return _homePage; }
  [[nodiscard]] account_page* accountPage() const { return _accountPage; }
  [[nodiscard]] ResumeWorkout* resumeWorkout() const { return _resumeWorkout; }
  [[nodiscard]] create_workout_page* createWorkout() const { return _createWorkout; }

  MenuType GetCurrentMenu() {return _activeMenu; }
  void SetCurrentMenu(MenuType type);
  void RefreshAccountPage();

public slots:
  void profileTButton_click();
  void SignUpButton_clicked();

  void HomeButtonClicked();
  void SignOutClicked();

private:
  MenuType _activeMenu;
  QWidget* _activeWindowWidget;

  MainPageWidget* _mainPage;

  LoginWindow* _loginWindow;
  User_Registration* _userRegistrationWindow;

  MenuBar* _menuBar;

  EquipmentPage* _equipmentPage;
  HomePage* _homePage;
  account_page* _accountPage;
  ResumeWorkout* _resumeWorkout;
  create_workout_page* _createWorkout;
};

#endif // MAINWINDOW_H
