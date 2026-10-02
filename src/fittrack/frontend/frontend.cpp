
#include <cstdio>

#include <emscripten.h>

#include <Qt>
#include <Qdebug>

EM_JS(void, test_alert, (), {
  alert('hi from js');
});

int main(int argc, char** argv) {
  qDebug() << "hello world 1\n";
  qDebug() << "test 3";
  test_alert();
}