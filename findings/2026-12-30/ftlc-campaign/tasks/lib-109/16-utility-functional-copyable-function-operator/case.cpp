#include <functional>
#include <cstdio>
int f(int x){ return x + 1; }
int main(){ std::copyable_function<int(int)> g = f; std::printf("%d\n", (int)(g == nullptr)); }
