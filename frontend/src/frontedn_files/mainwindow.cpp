#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "loginwindow.h"

#include "../Modules/ModuleController.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  connect(ui->profile_toolButton, &QToolButton::clicked, this, &MainWindow::profileTButton_click);

  modules = new ModuleController();
}

MainWindow::~MainWindow() {
  delete ui;
  delete modules;
}

void MainWindow::profileTButton_click(){
  LoginWindow window;
  modules->accountModule->HttpTest();
  //window.open();
}
