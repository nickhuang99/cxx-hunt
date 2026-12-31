#include <functional>
#include <cstdio>
int f(int x){ return x + 1; }
int main(){ std::function_ref<int(int)> g = f; std::printf("%d\n", g(1)); }
