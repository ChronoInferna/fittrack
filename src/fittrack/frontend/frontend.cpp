
#include <emscripten.h>

#include <Qt>
#include <QApplication>
#include <QWindow>

#include "AppWidget.h"

QApplication* app = nullptr;
QWindow* window = nullptr;
AppWidget* appWidget = nullptr;

int main(int argc, char** argv) {
  qDebug() << "hello world with conan\n";
}
