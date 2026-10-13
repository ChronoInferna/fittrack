
#include <emscripten.h>

#include <Qt>
#include <QApplication>
#include <QWindow>

#include "UI/MainPage/MainPageWidget.h"

QApplication * app = nullptr;
QWindow* window = nullptr;
MainPageWidget* frontPage = nullptr;

int main(int argc, char** argv) {

  app = new QApplication(argc, argv);
  window = new QWindow();

  frontPage = new MainPageWidget();
  frontPage->show();

  return 0;
}
