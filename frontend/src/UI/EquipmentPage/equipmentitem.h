#ifndef FITTRACK_EQUIPMENTITEM_H
#define FITTRACK_EQUIPMENTITEM_H

#include <QWidget>

#include "../../../../shared/src/Enums.h"
#include "../../../../shared/src/Structs/Equipment.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class EquipmentItem;
}
QT_END_NAMESPACE

class EquipmentItem : public QWidget {
  Q_OBJECT

public:
  explicit EquipmentItem(Equipment data, QWidget *parent = nullptr);
  ~EquipmentItem() override;

  void SetData(const Equipment& data);
  [[nodiscard]] Equipment GetData() const { return _data;}

  void CheckValidInput();
  void XButtonClicked();

  void SetVisuals() const;
private:
  Ui::EquipmentItem *ui;

  Equipment _data;
};

#endif // FITTRACK_EQUIPMENTITEM_H
