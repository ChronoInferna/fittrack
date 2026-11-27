//
// Created by dougl on 11/11/2026.
//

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

private:
  Ui::ResumeWorkout *ui;
};

#endif // FITTRACK_RESUMEWORKOUT_H
