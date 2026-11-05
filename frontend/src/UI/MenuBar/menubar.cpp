//
// Created by dougl on 11/5/2026.
//

// You may need to build the project (run Qt uic code generator) to get
// "ui_MenuBar.h" resolved

#include "menubar.h"
#include "ui_MenuBar.h"

MenuBar::MenuBar(QWidget *parent) : QWidget(parent), ui(new Ui::MenuBar) {
  ui->setupUi(this);
}

MenuBar::~MenuBar() { delete ui; }
