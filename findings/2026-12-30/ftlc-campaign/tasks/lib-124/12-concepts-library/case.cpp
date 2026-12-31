#include <concepts>
#include <cstdio>
template<std::integral T> T twice(T x){ return x + x; }
int main(){ std::printf("%d\n", twice(21)); }
