#ifndef FITTRACK_EQUIPMENTPAGE_H
#define FITTRACK_EQUIPMENTPAGE_H

#include <map>

#include <QWidget>

#include "../../../../shared/src/Enums.h"
#include "../../../../shared/src/Structs/Equipment.h"

#include "equipmentitem.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class EquipmentPage;
}
QT_END_NAMESPACE

class EquipmentPage : public QWidget {
  Q_OBJECT

public:
  explicit EquipmentPage(QWidget *parent = nullptr);
  ~EquipmentPage() override;

  void CheckValidInputs() const;
  void AddEquipmentEntryButtonClicked();

  void AddEquipmentEntry(Equipment data);
  void DeleteEquipmentEntry(EquipmentItem* entry);

  void SetEquipmentData(Equipment data);

  void RefreshEquipmentEntries();

  void SetListSize() const;

private:
  void AddEquipmentTypeToBox(EquipmentType type) const;

  Ui::EquipmentPage *ui;

  std::map<EquipmentType, EquipmentItem*> equipmentEntries;
};

#endif // FITTRACK_EQUIPMENTPAGE_H
