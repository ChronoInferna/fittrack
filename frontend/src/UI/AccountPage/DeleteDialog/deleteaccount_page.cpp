// You may need to build the project (run Qt uic code generator) to get "ui_deleteAccount_page.h" resolved

#include "deleteaccount_page.h"
#include "ui_deleteaccount_page.h"

#include "../../Style/Styles.h"

#include "../../../App.h"

deleteAccount_page::deleteAccount_page(QWidget *parent) : QDialog(parent), ui(new Ui::deleteAccount_page) {
    ui->setupUi(this);

  setWindowFlags(Qt::Dialog | Qt::FramelessWindowHint);

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Window, QColor::fromRgb(0, 0, 0, 0));
  setPalette(pal);

  setLayout(ui->frameLayout);
  ui->frame->setPalette(GetStandardPalette());
  ui->frame->setLayout(ui->mainLayout);

    connect(ui->yesButton, &QPushButton::clicked, this, &deleteAccount_page::yes_clicked);
    connect(ui->noButton, &QPushButton::clicked, this, &deleteAccount_page::no_clicked);
}

deleteAccount_page::~deleteAccount_page() {
    delete ui;
}

void deleteAccount_page::yes_clicked() {
  App::Get()->moduleController()->accountModule()->DeleteAccount();
  App::Get()->mainWindow()->SetCurrentMenu(MenuType::mainPage);

  this->close();
}

void deleteAccount_page::no_clicked() {
    this->close();
}