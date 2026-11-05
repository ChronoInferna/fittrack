//
// Created by dougl on 11/5/2026.
//

// You may need to build the project (run Qt uic code generator) to get
// "ui_EquipmentIterm.h" resolved

#include "equipmentitem.h"
#include "ui_EquipmentItem.h"

EquipmentItem::EquipmentItem(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentItem) {
  ui->setupUi(this);
}

EquipmentItem::~EquipmentItem() { delete ui; }
