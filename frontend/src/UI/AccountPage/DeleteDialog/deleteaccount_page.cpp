// You may need to build the project (run Qt uic code generator) to get "ui_deleteAccount_page.h" resolved

#include "deleteaccount_page.h"
#include "ui_deleteaccount_page.h"


deleteAccount_page::deleteAccount_page(QWidget *parent) : QDialog(parent), ui(new Ui::deleteAccount_page) {
    ui->setupUi(this);
    connect(ui->yesButton, &QPushButton::clicked, this, &deleteAccount_page::yes_clicked);
    connect(ui->noButton, &QPushButton::clicked, this, &deleteAccount_page::no_clicked);
}

deleteAccount_page::~deleteAccount_page() {
    delete ui;
}

void deleteAccount_page::yes_clicked() {
//TODO delete account
    this->close();
}

void deleteAccount_page::no_clicked() {
    this->close();
}