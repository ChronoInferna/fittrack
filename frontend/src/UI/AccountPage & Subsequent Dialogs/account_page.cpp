//
// Created by wilso on 11/10/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_account_page.h" resolved

#include "account_page.h"
#include "ui_account_page.h"


account_page::account_page(QWidget *parent) : QWidget(parent), ui(new Ui::account_page) {
    ui->setupUi(this);
    password_dialog = new account_password;
    delaccount_dialog = new deleteAccount_page;
    changeorg_dialog = new changeOrg;
}

void account_page::delaccount_clicked() {
//open dialog
    delaccount_dialog->show();
}


void account_page::changeOrg_clicked(){
//open diaolog
    changeorg_dialog->show();
}

void account_page::changePass_clicked() {
    //open dialog
    password_dialog->show();
}


account_page::~account_page() {
    delete ui;
}
