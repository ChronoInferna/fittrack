#ifndef FITTRACK_RESUMEWORKOUT_H
#define FITTRACK_RESUMEWORKOUT_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ResumeWorkout;
}
QT_END_NAMESPACE

class ResumeWorkout : public QWidget {
  Q_OBJECT

public:
  explicit ResumeWorkout(QWidget *parent = nullptr);
  ~ResumeWorkout() override;

  void FinishedButtonClicked();

  void InUseButtonClicked();

  void Refresh();

private:
  Ui::ResumeWorkout *ui;
};

#endif // FITTRACK_RESUMEWORKOUT_H
