//
// Created by dougl on 11/5/2026.
//

#ifndef FITTRACK_EQUIPMENTITEM_H
#define FITTRACK_EQUIPMENTITEM_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class EquipmentItem;
}
QT_END_NAMESPACE

class EquipmentItem : public QWidget {
  Q_OBJECT

public:
  explicit EquipmentItem(QWidget *parent = nullptr);
  ~EquipmentItem() override;

private:
  Ui::EquipmentItem *ui;
};

#endif // FITTRACK_EQUIPMENTITEM_H
