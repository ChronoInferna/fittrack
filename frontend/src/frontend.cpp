
#include <emscripten.h>

#include <Qt>
#include <QApplication>
#include <QWindow>

#include "AppWidget.h"

QApplication * app = nullptr;
QWindow* window = nullptr;
AppWidget* appWidget = nullptr;

int main(int argc, char** argv) {

  app = new QApplication(argc, argv);
  window = new QWindow();

  appWidget = new AppWidget();
  appWidget->show();

  return 0;
}
