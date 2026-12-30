#include <assert.h>

static_assert((int)1.0 + (int)2.0 < (int)4.0);  // no warning on clang and gcc

constexpr double a = 1.0;
static_assert((int)a < (int)4.0);  // warning on clang, no warning on gcc
