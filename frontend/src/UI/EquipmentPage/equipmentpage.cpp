#include "equipmentpage.h"
#include "ui_equipmentpage.h"

#include <QVariant>

#include "../../App.h"

#include "../../Util/DataTypeUtil.h"

EquipmentPage::EquipmentPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentPage) {
  ui->setupUi(this);

  equipmentEntries = std::map<EquipmentType, EquipmentItem*>();
  //Add all the equipment types to the dropdown
  for (int i = 1; i <= 26; i++) {
    AddEquipmentTypeToBox(static_cast<EquipmentType>(i));
  }

  connect(ui->addEquipmentButton, &QPushButton::clicked, this, &EquipmentPage::AddEquipmentEntryButtonClicked);
  connect(ui->equipmentTypeComboBox, &QComboBox::currentIndexChanged, this, &EquipmentPage::CheckValidInputs);
  connect(ui->amountLineEdit, &QLineEdit::textEdited, this, &EquipmentPage::CheckValidInputs);
}

EquipmentPage::~EquipmentPage() { delete ui; }

void EquipmentPage::CheckValidInputs() const {
  if (!ui->equipmentTypeComboBox->currentData().isValid()) {
    return;
  }

  auto validInt = new bool;
  bool valid = false;
  ui->amountLineEdit->text().toInt(validInt);
  if (validInt) {
    valid = true;
  }
  delete validInt;

  ui->addEquipmentButton->setEnabled(valid);
}

void EquipmentPage::AddEquipmentEntryButtonClicked() {
  int typeInt = ui->equipmentTypeComboBox->currentData().toInt();
  const auto equipmentType = static_cast<EquipmentType>(typeInt);

  const int amount = ui->amountLineEdit->text().toInt();

  auto eq = Equipment(equipmentType, amount);
  App::Get()->moduleController()->equipmentModule()->SetEquipmentData(eq);
  AddEquipmentEntry(eq);
}

void EquipmentPage::AddEquipmentEntry(const Equipment data) {
  if (equipmentEntries.contains(data.GetType())) {
    const auto d = equipmentEntries[data.GetType()];
    d->SetData(data);
  } else {
    const auto d = new EquipmentItem(data);
    ui->equipmentWidgetLayout->addWidget(d);
    equipmentEntries[data.GetType()] = d;
  }
}

void EquipmentPage::DeleteEquipmentEntry(EquipmentItem* entry) {
  ui->equipmentWidgetLayout->removeWidget(entry);
  equipmentEntries.erase(entry->GetData().GetType());
  delete entry;
}

void EquipmentPage::SetEquipmentData(Equipment data) {
  App::Get()->moduleController()->equipmentModule()->SetEquipmentData(data);
  RefreshEquipmentEntries();
}

void EquipmentPage::RefreshEquipmentEntries() {
  for (auto item : equipmentEntries) {
    ui->equipmentWidgetLayout->removeWidget(item.second);
    delete item.second;
  }

  equipmentEntries.clear();

  auto equipmentData = App::Get()->moduleController()->equipmentModule()->GetEquipmentData();

  for (auto item : equipmentData) {
    AddEquipmentEntry(item.second);
  }
}

void EquipmentPage::AddEquipmentTypeToBox(EquipmentType type) {
  ui->equipmentTypeComboBox->addItem(QString(EquipmentTypeToFriendlyName(type).c_str()), QVariant((uint)type));
}