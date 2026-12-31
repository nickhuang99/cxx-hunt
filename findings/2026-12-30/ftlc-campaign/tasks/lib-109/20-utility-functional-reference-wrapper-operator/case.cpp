#include <functional>
#include <cstdio>
int f(int x){ return x * 2; }
int main(){ std::reference_wrapper<int(int)> g = f; std::printf("%d\n", g(21)); }
