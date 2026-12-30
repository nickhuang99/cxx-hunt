// std::remove_cvref_t is C++20 ([meta.trans.other] / P0550R2) — not available in -std=c++17
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\n", (int)std::is_same<std::remove_cvref_t<const int&>, int>::value); return 0; }
