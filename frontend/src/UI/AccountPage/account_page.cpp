// You may need to build the project (run Qt uic code generator) to get "ui_account_page.h" resolved

#include "account_page.h"
#include "ui_account_page.h"

#include "../../App.h"

account_page::account_page(QWidget* mainWindow, QWidget *parent) : QWidget(parent), ui(new Ui::account_page) {
    ui->setupUi(this);

  setLayout(ui->mainLayout);
    password_dialog = new account_password(mainWindow);
    delaccount_dialog = new deleteAccount_page(mainWindow);
    changeorg_dialog = new changeOrg(mainWindow);

  connect(ui->changeOrgButton,&QPushButton::clicked,this,&account_page::changeOrg_clicked);
  connect(ui->deleteAccountButton,&QPushButton::clicked,this,&account_page::delaccount_clicked);
  connect(ui->changePasswordButton,&QPushButton::clicked,this,&account_page::changePass_clicked);
}

void account_page::delaccount_clicked() {
//open dialog
    delaccount_dialog->show();
}


void account_page::changeOrg_clicked(){
//open dialog
    changeorg_dialog->show();
}

void account_page::changePass_clicked() {
    //open dialog
    password_dialog->show();
}


account_page::~account_page() {
    delete ui;
}
