//
// Created by wilso on 11/11/2026.
//

// You may need to build the project (run Qt uic code generator) to get "ui_changeOrg.h" resolved

#include "changeorg.h"
#include "ui_changeOrg.h"


changeOrg::changeOrg(QWidget *parent) : QDialog(parent), ui(new Ui::changeOrg) {
    ui->setupUi(this);
    ui->newuse_textedit->setPlaceholderText(tr("New User Name"));
    ui->error_label->hide();
    connect(ui->save_button, &QPushButton::clicked, this, save_clicked);
    connect(ui->cancel_button, &QPushButton::clicked, this, cancel_clicked);

}

changeOrg::~changeOrg() {
    delete ui;
}

void changeOrg::save_clicked() {
    //stores input
    const QString newpass = ui->newuse_textedit->text();


    //Quick validity test
    if (newpass.isEmpty()) {
        ui->error_label->setText("Empty Fields");
        ui->error_label->show();
    }else {
        //saves info
        this->close();
    }
    //Further validity is needed to check if username is already in use

}

void changeOrg::cancel_clicked() {
    //closes window
    this->close();
}

