//
// Created by dougl on 11/5/2026.
//

#ifndef FITTRACK_HOMEPAGE_H
#define FITTRACK_HOMEPAGE_H

#include <QWidget>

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

private:
  Ui::HomePage *ui;
};

#endif // FITTRACK_HOMEPAGE_H
