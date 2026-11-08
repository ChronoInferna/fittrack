#ifndef FITTRACK_MENUBAR_H
#define FITTRACK_MENUBAR_H

#include <QWidget>
#include <QDockWidget>

#include "../MenuEnum.h"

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

  void AddMenu(QWidget* menu);

  void SetHomeButtonActive(bool active);
  void SetMenuBarVisible(bool visible);

  void HomeButtonClicked();
  void SignOutButtonClicked();
private:
  Ui::MenuBar *ui;
};

#endif // FITTRACK_MENUBAR_H
