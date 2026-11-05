//
// Created by dougl on 11/5/2026.
//

// You may need to build the project (run Qt uic code generator) to get
// "ui_HomePage.h" resolved

#include "homepage.h"
#include "ui_HomePage.h"

HomePage::HomePage(QWidget *parent) : QWidget(parent), ui(new Ui::HomePage) {
  ui->setupUi(this);
}

HomePage::~HomePage() { delete ui; }
