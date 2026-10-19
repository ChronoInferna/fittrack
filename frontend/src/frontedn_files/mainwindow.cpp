#include "mainwindow.h"

#include <optional>

#include <QPushButton>

#include "loginwindow.h"
#include "../Modules/ModuleController.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent) {

  mainPage = new MainPageWidget(this);
  loginWindow = new LoginWindow(this);
  userRegistrationWindow = new User_Registration(this);
  mainPage->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

  setCentralWidget(mainPage);

  mainPage->updateGeometry();

  connect(mainPage->signUpButton, &QPushButton::clicked, this, &MainWindow::SignUpButton_clicked);
  connect(mainPage->loginButton, &QPushButton::clicked, this, &MainWindow::profileTButton_click);

  modules = new ModuleController();
}

MainWindow::~MainWindow() {
  delete modules;
  delete loginWindow;
  delete mainPage;
}

void MainWindow::profileTButton_click(){
  modules->accountModule->HttpTest();
  if (!loginWindow->isVisible()) {
    loginWindow->show();
  }
}

void MainWindow::SignUpButton_clicked() {
  ShowUserRegistrationWindow();
}

void MainWindow::ShowUserRegistrationWindow(
    const std::optional<AccountType> type) const {
  if (!userRegistrationWindow->isVisible()) {
    userRegistrationWindow->show();
    if (type.has_value()) {
      userRegistrationWindow->setCurrentAccountType(type.value());
    }
  }
}