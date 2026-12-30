#include <cstdio>
// P2662R3: P...[I] indexes the I-th element of the pack P (constant index, in range).
template<int... Is> constexpr int pick_second() { return Is...[1]; }
template<class... Ts> constexpr int last(Ts... ts) { return ts...[sizeof...(ts) - 1]; }
static_assert(pick_second<7, 8, 9>() == 8);
static_assert(last(1, 2, 3) == 3);
int main() {
    printf("%d %d\n", pick_second<7, 8, 9>(), last(1, 2, 3));
    return 0;
}
