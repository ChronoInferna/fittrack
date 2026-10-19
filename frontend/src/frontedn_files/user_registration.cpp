#include "user_registration.h"
#include "ui_user_registration.h"

User_Registration::User_Registration(QWidget *parent)
    : QDialog(parent), ui(new Ui::User_Registration) {
  ui->setupUi(this);

  setWindowTitle(QString("Sign Up"));

  setCurrentAccountType(AccountType::user);

  connect(ui->user_account_button, &QPushButton::clicked, this, &User_Registration::UserButton_clicked);
  connect(ui->gym_account_button, &QPushButton::clicked, this, &User_Registration::GymButton_clicked);
  connect(ui->uregister_cancel_pushButton, &QPushButton::clicked, this, &User_Registration::cancelbutton_click);
  connect(ui->register_pushButton, &QPushButton::clicked, this, &User_Registration::registrationbutton_click);
}

User_Registration::~User_Registration() { delete ui; }

void User_Registration::registrationbutton_click(){
  //stores input as text for later use
  QString username = ui->uregister_username_plainTextEdit->toPlainText();
  QString orgName = ui->organization_name_plainTextEdit->toPlainText();
  QString password = ui->uregister_password_plainTextEdit->toPlainText();
  QString cpassword = ui->uregister_confirmpword_plainTextEdit->toPlainText();
  // if and else statement used in future based on validity test. for now just
  // closes the login page as "accepted"
//see details about modal windows
  //check if passwords match
  if(password != cpassword){
    //Todo show error
  } else {
    std::vector<QString> inputs;

    // inputs structured as a 'package' of sorts. vector = [username, orgName,
    // password] in order for ease in backend use and manipulation
    inputs.push_back(username);

    if (currentAccountType == AccountType::gym) {
      inputs.emplace_back("gym");
      inputs.push_back(orgName);
    }
    else {
      inputs.emplace_back("user");
      inputs.emplace_back("");
    }

    inputs.push_back(password);


    this->accept();

    //todo send inputs to AccountModule
  }
}

void User_Registration::cancelbutton_click(){
  this ->close();
}

void User_Registration::UserButton_clicked() {
  setCurrentAccountType(AccountType::user);
}

void User_Registration::GymButton_clicked() {
  setCurrentAccountType(AccountType::gym);
}

void User_Registration::setCurrentAccountType(AccountType accountType) {
  currentAccountType = accountType;
  ui->organization_name_label->setVisible(accountType == AccountType::gym);
  ui->organization_name_plainTextEdit->setVisible(accountType == AccountType::gym);
}