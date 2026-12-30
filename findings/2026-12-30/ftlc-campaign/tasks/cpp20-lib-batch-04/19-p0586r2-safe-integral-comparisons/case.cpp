// P0586R2 Safe integral comparisons — std::cmp_equal etc., in_place merge of std::pair
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/intcmp.html
// Why: well-defined signed/unsigned integer comparison (no usual arithmetic conversion surprises) and std::pair<T,U> constructibility.
#include <utility>
#include <limits>
#include <cstdio>

int main() {
    // signed -1 vs unsigned 1 must be < (usual arithmetic conversion would say 1 < huge)
    printf("a=%d %d %d\n",
           (int)std::cmp_equal(-1, 1u),
           (int)std::cmp_less(-1, 1u),
           (int)std::cmp_greater(-1, 1u));
    // same type behaves as normal
    printf("b=%d %d %d %d\n",
           (int)std::cmp_equal(2, 2),
           (int)std::cmp_not_equal(2, 3),
           (int)std::cmp_less_equal(3, 3),
           (int)std::cmp_greater_equal(4, 3));
    // boundary: int max vs unsigned max
    printf("c=%d %d\n",
           (int)std::cmp_less(std::numeric_limits<int>::max(), std::numeric_limits<unsigned>::max()),
           (int)std::cmp_less_equal(1ull, 1ull));
    // (bool / char / wchar_t are NOT standard integer types -> excluded by the spec; libstdc++ static_asserts)
    // 64-bit boundary: largest int64 vs largest uint64
    printf("e=%d %d\n",
           (int)std::cmp_less(std::numeric_limits<long long>::max(),
                              std::numeric_limits<unsigned long long>::max()),
           (int)std::cmp_greater(-1LL, 0ULL));
    // short int / long long boundary
    printf("f=%d\n", (int)std::cmp_less_equal((short)-1, 1u));
    // P0586R2 also: pair in-place merge / tuple-like constructor "pair-like" (C++23 P2321?) — check pair conversion from pair<U,V>
    std::pair<int, long> p{1, 2L};
    std::pair<long, int> q{p};
    printf("g=%ld %d\n", q.first, q.second);
    return 0;
}
