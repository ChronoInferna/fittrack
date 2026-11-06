#include "equipmentpage.h"
#include "ui_EquipmentPage.h"

EquipmentPage::EquipmentPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentPage) {
  ui->setupUi(this);
}

EquipmentPage::~EquipmentPage() { delete ui; }
