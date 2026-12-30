// std::tuple_size_v is C++14 ([tuple.helper] / N3546) — not available in -std=c++11
#include <tuple>
#include <cstdio>
int main(){ printf("%zu\n", std::tuple_size_v<std::tuple<int,int>>); return 0; }
