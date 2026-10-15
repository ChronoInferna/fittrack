#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "loginwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  connect(ui->profile_toolButton, &QToolButton::clicked, this, &MainWindow::profileTButton_click);
}

MainWindow::~MainWindow() { delete ui; }

void MainWindow::profileTButton_click(){
  LoginWindow window;
  window.open();
}
