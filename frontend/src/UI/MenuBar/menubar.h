//
// Created by dougl on 11/5/2026.
//

#ifndef FITTRACK_MENUBAR_H
#define FITTRACK_MENUBAR_H

#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class MenuBar;
}
QT_END_NAMESPACE

class MenuBar : public QWidget {
  Q_OBJECT

public:
  explicit MenuBar(QWidget *parent = nullptr);
  ~MenuBar() override;

private:
  Ui::MenuBar *ui;
};

#endif // FITTRACK_MENUBAR_H
