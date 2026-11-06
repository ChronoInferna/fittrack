#include "equipmentitem.h"
#include "ui_EquipmentItem.h"

EquipmentItem::EquipmentItem(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentItem) {
  ui->setupUi(this);
}

EquipmentItem::~EquipmentItem() { delete ui; }
