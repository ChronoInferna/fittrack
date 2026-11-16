// You may need to build the project (run Qt uic code generator) to get "ui_account_password.h" resolved

#include "account_password.h"
#include "ui_account_password.h"


account_password::account_password(QWidget *parent) : QDialog(parent), ui(new Ui::account_password) {
    ui->setupUi(this);
    ui->error_label->hide();
    connect(ui->saveButton,&QPushButton::clicked,this,&account_password::save_clicked);
    connect(ui->cancelButton,&QPushButton::clicked,this,&account_password::cancel_clicked);
}


void account_password::save_clicked() {
    //stores input
    const QString newp = ui->newPass->text();
    const QString confimrp = ui->confirmNewPass->text();

    //Validation checks already performed

  //TODO request pass change

  this->close();

}

void account_password::EditFields() {
  // get current inputs
  const QString newp = ui->newPass->text();
  const QString confimrp = ui->confirmNewPass->text();

  //Quick validity test
  if (newp != confimrp) {
    ui->error_label->show();
  }

  ui->saveButton->setEnabled(!newp.isEmpty() && !confimrp.isEmpty() && newp == confimrp);
}

void account_password::cancel_clicked() {
    //closes window
    this->close();
}

account_password::~account_password() {
    delete ui;
}
