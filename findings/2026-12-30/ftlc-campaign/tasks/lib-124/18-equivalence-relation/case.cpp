#include <concepts>
#include <cstdio>
auto eq = [](int a, int b){ return a == b; };
int main(){ std::printf("%d\n", (int)std::equivalence_relation<decltype(eq), int, int>); }
