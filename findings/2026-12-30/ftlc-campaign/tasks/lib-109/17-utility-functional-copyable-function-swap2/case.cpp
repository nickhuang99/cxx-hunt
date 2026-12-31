#include <functional>
#include <cstdio>
int f(int x){ return x + 1; }
int g2(int x){ return x + 2; }
int main(){ std::copyable_function<int(int)> a = f, b = g2; swap(a, b); std::printf("%d %d\n", a(0), b(0)); }
