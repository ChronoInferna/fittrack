//
// Created by dougl on 10/15/2026.
//

#ifndef FITTRACK_JS_H
#define FITTRACK_JS_H

#include <emscripten.h>

EM_JS(void, Log, (const char* str), {
  console.log(UTF8ToString(str))
});

#endif // FITTRACK_JS_H
