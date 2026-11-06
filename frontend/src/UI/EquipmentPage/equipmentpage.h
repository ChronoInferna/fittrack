#ifndef FITTRACK_EQUIPMENTPAGE_H
#define FITTRACK_EQUIPMENTPAGE_H

#include <QWidget>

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

private:
  Ui::EquipmentPage *ui;
};

#endif // FITTRACK_EQUIPMENTPAGE_H
