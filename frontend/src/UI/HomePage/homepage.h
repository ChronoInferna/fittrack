#ifndef FITTRACK_HOMEPAGE_H
#define FITTRACK_HOMEPAGE_H

#include <QWidget>

#include "../../../../shared/src/Enums.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class HomePage;
}
QT_END_NAMESPACE

class HomePage : public QWidget {
  Q_OBJECT

public:
  explicit HomePage(QWidget *parent = nullptr);
  ~HomePage() override;
  void account_button();
  void create_workout_button();
  void resume_workout_button();
  void equipment_button();

  void SetVisibleButtons(AccountType type) const;
private:
  Ui::HomePage *ui;

};

#endif // FITTRACK_HOMEPAGE_H
