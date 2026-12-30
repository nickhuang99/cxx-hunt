#include <sstream>
#include <cstdio>
int main() { std::stringbuf a; std::stringbuf b; a.swap(b); std::printf("ok\n"); return 0; }
