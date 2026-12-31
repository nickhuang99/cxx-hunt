#include <concepts>
#include <cstdio>
int f(int x){ return x; }
int main(){ std::printf("%d %d\n", (int)std::invocable<decltype(&f), int>, (int)std::regular_invocable<decltype(&f), int>); }
