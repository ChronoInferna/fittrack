#ifndef FITTRACK_HOMEPAGE_H
#define FITTRACK_HOMEPAGE_H

#include <QWidget>

#include "../../../../shared/src/Enums.h"
#include "../../../../shared/src/Structs/User.h"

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
  void SetWelcomeText(const User& user) const;

  void account_button();
  void create_workout_button();
  void resume_workout_button();
  void equipment_button();

  void SetVisibleButtons(AccountType type) const;
  void RefreshResumeWorkoutButton() const;
private:
  Ui::HomePage *ui;

};

#endif // FITTRACK_HOMEPAGE_H
