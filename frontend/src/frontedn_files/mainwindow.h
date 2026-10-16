#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "loginwindow.h"
#include "../Modules/ModuleController.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

public slots:
  void profileTButton_click();

private:
  Ui::MainWindow *ui;
  LoginWindow* loginWindow;
  ModuleController* modules;
};

#endif // MAINWINDOW_H
