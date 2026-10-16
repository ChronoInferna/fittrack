

#include <emscripten.h>

#include <emscripten.h>

#include <Qt>
#include <QApplication>
#include <QWindow>

//#include "UI/MainPage/MainPageWidget.h"
#include "frontedn_files/mainwindow.h"

QApplication *app = nullptr;
QWindow *window = nullptr;
MainWindow *frontPage = nullptr;

int main(int argc, char **argv) {
  app = new QApplication(argc, argv);
  window = new QWindow();

  frontPage = new MainWindow();
  frontPage->show();

  return 0;
}
