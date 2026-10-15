#include "user_registration.h"
#include "ui_user_registration.h"

User_Registration::User_Registration(QWidget *parent)
    : QDialog(parent), ui(new Ui::User_Registration) {
  ui->setupUi(this);
  connect(ui->uregister_cancel_pushButton, &QPushButton::clicked, this, &User_Registration::cancelbutton_click);
  connect(ui->register_pushButton, &QPushButton::clicked, this, &User_Registration::registrationbutton_click);
}

User_Registration::~User_Registration() { delete ui; }

std::vector<QString> User_Registration::registrationbutton_click(){
  //stores input as text for later use
  QString username = ui->uregister_username_plainTextEdit->toPlainText();
  QString password = ui->uregister_password_plainTextEdit->toPlainText();
  QString fname = ui->uregister_fname_plainTextEdit->toPlainText();
  QString lname = ui->uregister_lname_plainTextEdit->toPlainText();
  QString mname = ui->uregister_mname_plainTextEdit->toPlainText();
  QString email = ui->uregister_email_plainTextEdit->toPlainText();
  QString cemail = ui->uregister_confirmpword_plainTextEdit->toPlainText();
  std::vector<QString> inputs;
//if and else statement used in future based on validity test. for now just closes the login page as "accepted"
//see details about modal windows
  //check if emails match
  if(email != cemail){
    //prevent from closing and show warning
    return inputs;
  } else{

    //inputs structured as a 'package' of sorts. vector = [username, password, first name, last name, middle name, email] in order for ease in backend use and manipulation
    inputs.push_back(username);
    inputs.push_back(password);
    inputs.push_back(fname);
    inputs.push_back(lname);
    inputs.push_back(mname);
    inputs.push_back(email);
    this->accept();
    return inputs;
  }
}

void User_Registration::cancelbutton_click(){
  this ->close();
}