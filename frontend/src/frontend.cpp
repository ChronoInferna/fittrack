
#include <emscripten.h>

#include <emscripten.h>

#include <Qt>
#include <QApplication>
#include <QWindow>

#include "AppWidget.h"

QApplication * app = nullptr;
QWindow* window = nullptr;
AppWidget* appWidget = nullptr;

EM_JS(void, test_alert, (), {
  alert('hi from js');
});

int main(int argc, char** argv) {
  qDebug() << "hello world 1\n";
  test_alert();
}
