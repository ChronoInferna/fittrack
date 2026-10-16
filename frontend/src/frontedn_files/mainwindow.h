#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "../Modules/ModuleController.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();
  void profileTButton_click();


private:
  Ui::MainWindow *ui;
  ModuleController* modules;
};

#endif // MAINWINDOW_H
