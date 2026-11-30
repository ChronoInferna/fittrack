#include "user_registration.h"
#include "ui_user_registration.h"

#include "../../../shared/src/Structs/User.h"
#include "../UI/Style/Styles.h"

#include "../App.h"

User_Registration::User_Registration(QWidget *parent)
    : QDialog(parent), ui(new Ui::User_Registration) {
  ui->setupUi(this);

  setWindowTitle(QString("Sign Up"));
  HideErrors();

  SetCurrentAccountType(AccountType::user);

  setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Window, QColor::fromRgb(0, 0, 0, 0));
  setPalette(pal);

  setLayout(ui->frameLayout);
  ui->frame->setPalette(GetStandardPalette());
  ui->frame->setLayout(ui->mainLayout);
  HideErrors();

  connect(ui->user_account_button, &QPushButton::clicked, this, &User_Registration::UserButton_clicked);
  connect(ui->gym_account_button, &QPushButton::clicked, this, &User_Registration::GymButton_clicked);
  connect(ui->uregister_cancel_pushButton, &QPushButton::clicked, this, &User_Registration::cancelbutton_click);
  connect(ui->register_pushButton, &QPushButton::clicked, this, &User_Registration::registrationbutton_click);

  connect(ui->username_lineEdit, &QLineEdit::textEdited, this, &User_Registration::EditFields);
  connect(ui->organization_lineEdit, &QLineEdit::textEdited, this, &User_Registration::EditFields);
  connect(ui->password_lineEdit, &QLineEdit::textEdited, this, &User_Registration::EditFields);
  connect(ui->confirm_password_lineEdit, &QLineEdit::textEdited, this, &User_Registration::EditFields);
}

User_Registration::~User_Registration() { delete ui; }

void User_Registration::registrationbutton_click(){
  HideErrors();
  // stores input as text for later use
  const QString username = ui->username_lineEdit->text();
  const QString orgName = ui->organization_lineEdit->text();
  const QString password = ui->password_lineEdit->text();

  //All validation is already done
  const User user = {
    username.toStdString(),
    password.toStdString(),
    currentAccountType == AccountType::user ? "" : orgName.toStdString(), //turn to empty string if not needed to reduce packet size.
    currentAccountType
  };


  //The window will be closed if login is successful
  App::Get()->moduleController()->accountModule()->AttemptSignUp(user);
}

void User_Registration::EditFields() {
  HideErrors();
  // get current inputs
  const QString username = ui->username_lineEdit->text();
  const QString orgName = ui->organization_lineEdit->text();
  const QString password = ui->password_lineEdit->text();
  const QString cpassword = ui->confirm_password_lineEdit->text();

  //check if passwords match
  if(password != cpassword) {
    ShowPasswordsAreNotTheSame();
    ui->register_pushButton->setEnabled(false);
    return;
  }

  if (!username.isEmpty() && (!orgName.isEmpty() || currentAccountType == AccountType::user) && !password.isEmpty()) {
    ui->register_pushButton->setEnabled(true);
  } else {
    ui->register_pushButton->setEnabled(false);
  }
}

void User_Registration::cancelbutton_click(){
  HideErrors();
  this->close();
  ClearFields();
}

void User_Registration::UserButton_clicked() {
  SetCurrentAccountType(AccountType::user);
  EditFields();
}

void User_Registration::GymButton_clicked() {
  SetCurrentAccountType(AccountType::gym);
  EditFields();
}

void User_Registration::SetCurrentAccountType(AccountType accountType) {
  currentAccountType = accountType;
  ui->organization_name_label->setVisible(accountType == AccountType::gym);
  ui->organization_lineEdit->setVisible(accountType == AccountType::gym);
}

void User_Registration::HideErrors() {
  ui->username_error->setVisible(false);
  ui->password_error->setVisible(false);
  ui->general_error->setVisible(false);
}

void User_Registration::ClearFields() {
  ui->username_lineEdit->clear();
  ui->password_lineEdit->clear();
  ui->organization_lineEdit->clear();
  ui->confirm_password_lineEdit->clear();
  EditFields();
}

void User_Registration::ShowUsernameAlreadyExists() {
  ui->username_error->setVisible(true);
}

void User_Registration::ShowPasswordsAreNotTheSame() {
  ui->password_error->setVisible(true);
}

void User_Registration::ShowGeneralError() {
  ui->general_error->setVisible(true);
}