#include <type_traits>
#include <cstdio>
constexpr int f(){ return std::is_constant_evaluated() ? 1 : 0; }
int main(){ std::printf("%d\n", f()); }
