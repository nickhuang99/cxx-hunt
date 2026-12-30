#include <type_traits>
#include <cstdio>
constexpr int f(){ return std::is_constant_evaluated() ? 1 : 0; }
int main(){ printf("%d %d\n", f(), []{ return std::is_constant_evaluated() ? 1 : 0; }()); }
