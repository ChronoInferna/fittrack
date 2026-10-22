#include "mainwindow.h"

#include <optional>

#include <QPushButton>

#include "loginwindow.h"
#include "../Modules/ModuleController.h"

#include "../App.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {

  _mainPage = new MainPageWidget(this);
  _loginWindow = new LoginWindow(this);
  _userRegistrationWindow = new User_Registration(this);
  _mainPage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  setCentralWidget(_mainPage);

  _mainPage->updateGeometry();

  setFocusPolicy(Qt::FocusPolicy::NoFocus);
  setWindowFlags(Qt::WindowStaysOnBottomHint);

  connect(_mainPage->signUpButton, &QPushButton::clicked, this, &MainWindow::SignUpButton_clicked);
  connect(_mainPage->loginButton, &QPushButton::clicked, this, &MainWindow::profileTButton_click);
}

MainWindow::~MainWindow() {
  delete _loginWindow;
  delete _userRegistrationWindow;
  delete _mainPage;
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