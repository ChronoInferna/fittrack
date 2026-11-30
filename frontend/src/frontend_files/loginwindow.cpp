#include "loginwindow.h"
#include "ui_loginwindow.h"

#include <QWidget>
#include <QDialog>

#include "../../../shared/src/Structs/User.h"

#include "user_registration.h"
#include "mainwindow.h"

#include "../UI/Style/Styles.h"

#include "../App.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent), ui(new Ui::LoginWindow) {
  this->parent = parent;
  ui->setupUi(this);

  setWindowTitle(QString("Log In"));

  setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Window, QColor::fromRgb(0, 0, 0, 0));
  setPalette(pal);

  setLayout(ui->frameLayout);
  ui->frame->setPalette(GetStandardPalette());
  ui->frame->setLayout(ui->mainLayout);
  HideErrors();

  connect(ui->login_login_pushbutton, &QPushButton::clicked, this, &LoginWindow::loginButton_click);
  connect(ui->login_cancel_pushbutton, &QPushButton::clicked, this, &LoginWindow::cancelButton_click);
  connect(ui->login_user_signup_pushButton, &QPushButton::clicked, this, &LoginWindow::user_signupButton_click);
  connect(ui->login_gym_signup_pushButton, &QPushButton::clicked, this, &LoginWindow::gym_signupButton_click);

  connect(ui->username_lineEdit, &QLineEdit::textEdited, this, &LoginWindow::EditFields);
  connect(ui->password_lineEdit, &QLineEdit::textEdited, this, &LoginWindow::EditFields);
}

LoginWindow::~LoginWindow() { delete ui; }


void LoginWindow::loginButton_click(){
  HideErrors();

  // stores input as text for later use
  const QString username = ui->username_lineEdit->text();
  const QString password = ui->password_lineEdit->text();

  const User user = {
    username.toStdString(),
    password.toStdString(),
    "",
    AccountType::user
  };

  //The window will be closed if login is successful
  App::Get()->moduleController()->accountModule()->AttemptLogIn(user);
}

void LoginWindow::cancelButton_click(){
  //closes login Modal window
  this->close();
}

void LoginWindow::user_signupButton_click(){
  //opens Sign Up Modal window
  this->close();

  ClearFields();
  App::Get()->mainWindow()->ShowUserRegistrationWindow(std::optional(AccountType::user));
}

void LoginWindow::gym_signupButton_click(){
  //opens Sign Up Modal window
  this->close();

  ClearFields();
  App::Get()->mainWindow()->ShowUserRegistrationWindow(std::optional(AccountType::gym));
}

void LoginWindow::EditFields() {
  HideErrors();

  // stores input as text for later use
  const QString username = ui->username_lineEdit->text();
  const QString password = ui->password_lineEdit->text();

  if (!username.isEmpty() && !password.isEmpty()) {
    ui->login_login_pushbutton->setEnabled(true);
  } else {
    ui->login_login_pushbutton->setEnabled(false);
  }
}

void LoginWindow::HideErrors() {
  ui->signin_error->hide();
  ui->general_error->hide();
}

void LoginWindow::ShowLogInError() {
  ui->signin_error->show();
}

void LoginWindow::ShowGeneralError() {
  ui->general_error->show();
}

void LoginWindow::ClearFields() {
  ui->username_lineEdit->clear();
  ui->password_lineEdit->clear();
  EditFields();
}