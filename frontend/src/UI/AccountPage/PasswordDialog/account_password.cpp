// You may need to build the project (run Qt uic code generator) to get "ui_account_password.h" resolved

#include "account_password.h"
#include "ui_account_password.h"

#include "../../Style/Styles.h"

#include "../../../App.h"

account_password::account_password(QWidget *parent) : QDialog(parent), ui(new Ui::account_password) {
    ui->setupUi(this);
    ui->error_label->hide();

  setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Window, QColor::fromRgb(0, 0, 0, 0));
  setPalette(pal);

  setLayout(ui->frameLayout);
  ui->frame->setPalette(GetStandardPalette());
  ui->frame->setLayout(ui->mainLayout);

  ui->saveButton->setEnabled(false);

  connect(ui->newPass, &QLineEdit::textEdited, this, &account_password::EditFields);
  connect(ui->confirmNewPass, &QLineEdit::textEdited, this, &account_password::EditFields);
    connect(ui->saveButton,&QPushButton::clicked,this,&account_password::save_clicked);
    connect(ui->cancelButton,&QPushButton::clicked,this,&account_password::cancel_clicked);
}


void account_password::save_clicked() {
    //stores input
    const QString newp = ui->newPass->text();

    //Validation checks already performed

  App::Get()->moduleController()->accountModule()->ChangePassword(newp.toStdString());

  this->close();
  ClearFields();
}

void account_password::EditFields() {
  // get current inputs
  const QString newp = ui->newPass->text();
  const QString confimrp = ui->confirmNewPass->text();

  ui->error_label->setVisible(newp != confimrp);

  ui->saveButton->setEnabled(!newp.isEmpty() && !confimrp.isEmpty() && newp == confimrp);
}

void account_password::cancel_clicked() {
    //closes window
    this->close();
  ClearFields();
}

account_password::~account_password() {
    delete ui;
}

void account_password::ClearFields() {
  ui->newPass->clear();
  ui->confirmNewPass->clear();
  EditFields();
}
