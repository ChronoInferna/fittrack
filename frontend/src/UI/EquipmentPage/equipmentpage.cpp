#include "equipmentpage.h"
#include "ui_equipmentpage.h"

#include <QVariant>

#include "../Style/Styles.h"

#include "../../App.h"

#include "../../Util/DataTypeUtil.h"

EquipmentPage::EquipmentPage(QWidget *parent)
    : QWidget(parent), ui(new Ui::EquipmentPage) {
  ui->setupUi(this);

  setLayout(ui->mainLayout);

  ui->scrollAreaWidgetContents->setLayout(ui->equipmentWidgetLayout);

  equipmentEntries = std::map<EquipmentType, EquipmentItem*>();
  //Add all the equipment types to the dropdown
  for (int i = 1; i <= 26; i++) {
    AddEquipmentTypeToBox(static_cast<EquipmentType>(i));
  }

  setPalette(GetMainWindowPalette());

  auto pal = GetStandardPalette();
  pal.setColor(QPalette::Button, Qt::lightGray);
  pal.setColor(QPalette::Mid, Qt::gray);

  ui->scrollArea->setPalette(pal);
  ui->scrollAreaWidgetContents->setPalette(GetStandardPalette());

  ui->equipmentTypeComboBox->setStyleSheet(
    "QComboBox { background-color: #FCA103; border: 1px solid #FCA103; }"
       "QComboBox QAbstractItemView { background-color: lightGray; selection-background-color: #FCA103; border: 1px solid lightGray; "
       "color: black; selection-color: white; padding-left: 1px }"
       );

  CheckValidInputs();
  connect(ui->addEquipmentButton, &QPushButton::clicked, this, &EquipmentPage::AddEquipmentEntryButtonClicked);
  connect(ui->equipmentTypeComboBox, &QComboBox::currentIndexChanged, this, &EquipmentPage::CheckValidInputs);
  connect(ui->amountLineEdit, &QLineEdit::textEdited, this, &EquipmentPage::CheckValidInputs);
}

EquipmentPage::~EquipmentPage() { delete ui; }

void EquipmentPage::CheckValidInputs() const {
  if (!ui->equipmentTypeComboBox->currentData().isValid()) {
    return;
  }

  const auto validInt = new bool;
  bool valid = false;
  int amount = ui->amountLineEdit->text().toInt(validInt);
  if (*validInt && amount > 0) {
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
    SetListSize();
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

  for (auto val : equipmentData | std::views::values) {
    AddEquipmentEntry(val);
  }
  SetListSize();
}

void EquipmentPage::AddEquipmentTypeToBox(const EquipmentType type) const {
  ui->equipmentTypeComboBox->addItem(QString(EquipmentTypeToFriendlyName(type).c_str()), QVariant((uint)type));
}

void EquipmentPage::SetListSize() const {
  constexpr int itemHeight = 60;

  auto maxWidth = ui->scrollAreaWidgetContents->width();
  for (const auto item : equipmentEntries | std::views::values) {
    if (item->width() > maxWidth) {
      maxWidth = item->width();
    }
  }

  ui->scrollAreaWidgetContents->setMinimumHeight(static_cast<int>(equipmentEntries.size()) * itemHeight);
  ui->scrollAreaWidgetContents->setMinimumWidth(maxWidth);
  ui->scrollAreaWidgetContents->updateGeometry();
}