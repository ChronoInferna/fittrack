#include "loginwindow.h"
#include "ui_loginwindow.h"
#include <vector>
#include "user_registration.h"

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent), ui(new Ui::LoginWindow) {
  ui->setupUi(this);
  connect(ui->login_login_pushbutton, &QPushButton::clicked, this, &LoginWindow::loginButton_click);
  connect(ui->login_cancel_pushbutton, &QPushButton::clicked, this, &LoginWindow::cancelButton_click);
  connect(ui->login_user_signup_pushButton, &QPushButton::clicked, this, &LoginWindow::user_signupButton_click);
  connect(ui->login_gym_signup_pushButton, &QPushButton::clicked, this, &LoginWindow::gym_signupButton_click);
}

LoginWindow::~LoginWindow() { delete ui; }


std::vector<QString> LoginWindow::loginButton_click(){
  //stores input as text for later use
  QString username = ui->login_username_input_textedit->toPlainText();
  QString password = ui->login_password_input_textedit->toPlainText();

  std::vector<QString> inputs;
  //inputs structured as a 'package' of sorts. vector = [username, password] in order for ease in backend use and manipulation
  inputs.push_back(username);
  inputs.push_back(password);

  //if and else statement used in future based on validity test. for now just closes the login page as "accepted"
  //see details about modal windows

  this->accept();
  return inputs;

}

void LoginWindow::cancelButton_click(){
  //closes login Modal window
  this->close();
}

void LoginWindow::user_signupButton_click(){
  //opens Sign Up Modal window
  this->close();
  User_Registration window;
  window.open();
}

void LoginWindow::gym_signupButton_click(){
  //opens Sign Up Modal window
  this->close();
  //....
}