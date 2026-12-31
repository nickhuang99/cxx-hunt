#include <type_traits>
#include <cstdio>
struct Agg { int a; int b; };
struct NoAgg { NoAgg() {} int a; };
int main() {
    std::printf("agg=%d no=%d i=%d\n", (int)std::is_aggregate<Agg>::value, (int)std::is_aggregate<NoAgg>::value, (int)std::is_aggregate<int>::value);
    return 0;
}
