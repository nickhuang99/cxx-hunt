#include <concepts>
#include <cstdio>
auto lt = [](int a, int b){ return a < b; };
int main(){ std::printf("%d\n", (int)std::relation<decltype(lt), int, int>); }
