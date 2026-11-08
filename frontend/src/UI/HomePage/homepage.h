#ifndef FITTRACK_HOMEPAGE_H
#define FITTRACK_HOMEPAGE_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class HomePage;
}
QT_END_NAMESPACE

class EquipmentPage;
class HomePage : public QWidget {
  Q_OBJECT

public:
  explicit HomePage(QWidget *parent = nullptr);
  ~HomePage() override;
  void account_button();
  void create_workout_button();
  void resume_workout_button();
  void equipment_button();

private:
  Ui::HomePage *ui;
  EquipmentPage *equipement_page;

};

#endif // FITTRACK_HOMEPAGE_H
