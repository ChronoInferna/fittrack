//
// Created by dougl on 11/5/2026.
//

// You may need to build the project (run Qt uic code generator) to get
// "ui_EquipmentPage.h" resolved

#include "equipmentpage.h"
#include "ui_EquipmentPage.h"

EquipmentPage::EquipmentPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentPage) {
  ui->setupUi(this);
}

EquipmentPage::~EquipmentPage() { delete ui; }
