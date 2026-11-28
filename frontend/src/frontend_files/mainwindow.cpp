#include "mainwindow.h"

#include <optional>

#include <QPushButton>
#include <QDockWidget>

#include "loginwindow.h"
#include "../Modules/ModuleController.h"
#include "../UI/Style/Styles.h"

#include "../App.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {

  _mainPage = new MainPageWidget(this);
  _loginWindow = new LoginWindow(this);
  _userRegistrationWindow = new User_Registration(this);
  _menuBar = new MenuBar(this);
  _equipmentPage = new EquipmentPage(_menuBar);
  _homePage = new HomePage(_menuBar);
  _accountPage = new account_page(this, _menuBar);
  _resumeWorkout = new ResumeWorkout(_menuBar);
  _createWorkout = new create_workout_page(_menuBar);

  _activeMenu = MenuType::mainPage;

  _menuBar->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _equipmentPage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _homePage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _mainPage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _accountPage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _resumeWorkout->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
  _createWorkout->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  setCentralWidget(_menuBar);

  _menuBar->SetMenuBarVisible(false);

  _menuBar->updateGeometry();

  _homePage->hide();
  _equipmentPage->hide();
  _accountPage->hide();
  _resumeWorkout->hide();
  _createWorkout->hide();

  _menuBar->AddMenu(_mainPage);
  _menuBar->AddMenu(_homePage);
  _menuBar->AddMenu(_equipmentPage);
  _menuBar->AddMenu(_accountPage);
  _menuBar->AddMenu(_resumeWorkout);
  _menuBar->AddMenu(_createWorkout);

  setFocusPolicy(Qt::FocusPolicy::NoFocus);
  setWindowFlags(Qt::WindowStaysOnBottomHint);

  setAutoFillBackground(true);
  setPalette(GetMainWindowPalette());

  connect(_mainPage->signUpButton, &QPushButton::clicked, this, &MainWindow::SignUpButton_clicked);
  connect(_mainPage->loginButton, &QPushButton::clicked, this, &MainWindow::profileTButton_click);
}

MainWindow::~MainWindow() {
  delete _loginWindow;
  delete _userRegistrationWindow;
  delete _mainPage;
  delete _menuBar;
}

void MainWindow::profileTButton_click(){
  if (!_loginWindow->isVisible()) {
    _loginWindow->show();

    //Hide the user registration window if it is up.
    if (_userRegistrationWindow->isVisible()) {
      _loginWindow->hide();
    }
  }
}

void MainWindow::SignUpButton_clicked() {
  ShowUserRegistrationWindow();
}

void MainWindow::ShowUserRegistrationWindow(
    const std::optional<AccountType> type) const {
  if (!_userRegistrationWindow->isVisible()) {
    _userRegistrationWindow->show();

    //Hide the login window if it is up.
    if (_loginWindow->isVisible()) {
      _loginWindow->hide();
    }

    if (type.has_value()) {
      _userRegistrationWindow->SetCurrentAccountType(type.value());
    }
  }
}

void MainWindow::SetCurrentMenu(MenuType type) {
  switch (_activeMenu) {
  case MenuType::mainPage:
    _menuBar->SetMenuBarVisible(true);
    _mainPage->hide();
    break;
  case MenuType::equipmentPage:
    _equipmentPage->hide();
    break;
  case MenuType::homePage:
    _homePage->hide();
    break;
  case MenuType::accountPage:
    _accountPage->hide();
    _accountPage->Close();
    break;
  case MenuType::resumeWorkout:
    _resumeWorkout->hide();
    break;
  case MenuType::createWorkout:
    _createWorkout->hide();
    break;
  }
  _activeMenu = type;

  if (const auto user =
          App::Get()->moduleController()->accountModule()->GetCurrentUser()) {
    _homePage->SetVisibleButtons(user.value().GetType());
    _accountPage->Setup(user.value());
  }

  switch (type) {
  case MenuType::mainPage:
    _menuBar->SetMenuBarVisible(false);
    _mainPage->show();
    _menuBar->updateGeometry();
    break;
  case MenuType::equipmentPage:
    _menuBar->SetHomeButtonActive(true);
    _equipmentPage->show();
    _equipmentPage->RefreshEquipmentEntries();
    _menuBar->updateGeometry();
    break;
  case MenuType::homePage:
    _menuBar->SetHomeButtonActive(false);
    _menuBar->SetMenuBarVisible(true);
    _homePage->show();
    _homePage->SetWelcomeText(App::Get()->moduleController()->accountModule()->GetCurrentUser().value());
    _menuBar->updateGeometry();
    break;
  case MenuType::accountPage:
    _menuBar->SetHomeButtonActive(true);
    _accountPage->show();
    _menuBar->updateGeometry();
    break;
  case MenuType::resumeWorkout:
    _menuBar->SetHomeButtonActive(true);
    _resumeWorkout->Refresh();
    _resumeWorkout->show();
    _menuBar->updateGeometry();
    break;
  case MenuType::createWorkout:
    _menuBar->SetHomeButtonActive(true);
    _createWorkout->show();
    _createWorkout->Setup();
    _menuBar->updateGeometry();
    break;
  }
}

void MainWindow::RefreshAccountPage() {
  if (const auto user =
        App::Get()->moduleController()->accountModule()->GetCurrentUser()) {
          _accountPage->Setup(user.value());
        }
}

void MainWindow::HomeButtonClicked() {
  SetCurrentMenu(MenuType::homePage);
}

void MainWindow::SignOutClicked() {
  SetCurrentMenu(MenuType::mainPage);
}