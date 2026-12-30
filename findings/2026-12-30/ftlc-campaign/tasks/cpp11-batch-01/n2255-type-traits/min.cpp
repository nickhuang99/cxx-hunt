// N2255 minimal repro: std::is_literal_type is a C++11 <type_traits> trait
// ([meta.unary.prop] / N2255 "Type Traits"), present since C++11 (deprecated C++17, removed C++20).
#include <type_traits>
#include <cstdio>
struct L { int v; };
int main(){ std::printf("%d %d\n", (int)std::is_literal_type<int>::value, (int)std::is_literal_type<L>::value); return 0; }
