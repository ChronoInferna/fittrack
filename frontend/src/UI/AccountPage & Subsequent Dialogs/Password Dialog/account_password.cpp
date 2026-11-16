//
// Created by wilso on 11/11/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_account_password.h" resolved

#include "account_password.h"
#include "ui_account_password.h"


account_password::account_password(QWidget *parent) : QDialog(parent), ui(new Ui::account_password) {
    ui->setupUi(this);
    ui->error_label->hide();
    connect(ui->save_pushButton,&QPushButton::clicked,this,&account_password::save_clicked);
    connect(ui->cancel_pushButton,&QPushButton::clicked,this,&account_password::cancel_clicked);
}


void account_password::save_clicked() {
    //stores input
    const QString oldp = ui->oldpass_textedit->text();
    const QString newp = ui->newpass_textedit->text();
    const QString confimrp = ui->confirmpass_textedit->text();

    //Quick validity test
    if (confimrp.isEmpty()||oldp.isEmpty()||newp.isEmpty()) {
        ui->error_label->setText("Empty Fields");
        ui->error_label->show();
    } else if (newp != confimrp) {
        ui->error_label->setText("Password Do Not Match");
        ui->error_label->show();
    }else {
        //saves info
        this->close();
    }

}

void account_password::cancel_clicked() {
    //closes window
    this->close();
}

account_password::~account_password() {
    delete ui;
}
