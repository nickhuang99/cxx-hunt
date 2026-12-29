#include <cstdio>
enum class E : unsigned char { A = 0, B = 1 };
enum F : long { F1 = 5 };
int main(){ E a{true}; E b{false}; F c{7L}; std::printf("%d %d %ld\n",(int)a,(int)b,(long)c); return 0; }
