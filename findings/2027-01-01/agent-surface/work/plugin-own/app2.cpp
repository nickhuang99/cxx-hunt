#include <cstdio>
__import("app.ini");
static_assert(ini_limits::max_bytes == 4096);
int main(){ std::printf("%ld\n", ini_limits::max_bytes); long x = ini_global::name; (void)x; }
