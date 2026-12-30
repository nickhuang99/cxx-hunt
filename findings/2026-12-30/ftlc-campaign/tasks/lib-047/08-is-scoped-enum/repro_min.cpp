// std::is_scoped_enum is C++23 ([meta.unary.prop] / P1048R1) — not available in -std=c++17
#include <type_traits>
#include <cstdio>
enum class E { A };
int main(){ printf("%d\n", (int)std::is_scoped_enum<E>::value); return 0; }
