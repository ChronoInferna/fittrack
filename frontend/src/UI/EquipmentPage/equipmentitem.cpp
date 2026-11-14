#include "equipmentitem.h"
#include "ui_equipmentitem.h"

#include "../../App.h"

#include "../../Util/DataTypeUtil.h"

EquipmentItem::EquipmentItem(const Equipment data, QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentItem), _data(data) {
  ui->setupUi(this);
  SetVisuals();
  connect(ui->countLineEdit, &QLineEdit::editingFinished, this, &EquipmentItem::CheckValidInput);
  connect(ui->deleteButton, &QPushButton::clicked, this, &EquipmentItem::XButtonClicked);
}

EquipmentItem::~EquipmentItem() { delete ui; }

void EquipmentItem::CheckValidInput() {
  auto validInt = new bool;
  int amount = ui->countLineEdit->text().toInt(validInt);
  if (*validInt && amount > 0) {
    _data.SetCount(amount);
  }
  else {
    ui->countLineEdit->setText(QString(std::to_string(_data.GetCount()).c_str()));
  }
  delete validInt;
}

void EquipmentItem::XButtonClicked() {
  App::Get()->moduleController()->equipmentModule()->EraseEquipmentData(_data.GetType());
  App::Get()->mainWindow()->equipmentPage()->DeleteEquipmentEntry(this);
}

void EquipmentItem::SetData(const Equipment& data) {
  _data = data;
  SetVisuals();
}

void EquipmentItem::SetVisuals() const {
  ui->nameLabel->setText(QString(EquipmentTypeToFriendlyName(_data.GetType()).c_str()));
  ui->countLineEdit->setText(QString(std::to_string(_data.GetCount()).c_str()));
}