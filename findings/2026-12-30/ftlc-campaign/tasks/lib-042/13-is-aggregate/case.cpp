// std::is_aggregate (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_aggregate.html
#include <type_traits>
#include <cstdio>
struct Agg { int a; int b; };
struct NonAgg { NonAgg(){} int a; };
int main(){ printf("%d %d %d\n", (int)std::is_aggregate<Agg>::value, (int)std::is_aggregate<NonAgg>::value, (int)std::is_aggregate<int>::value); return 0; }
