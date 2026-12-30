// P1413R3: deprecates std::aligned_storage / std::aligned_union (still usable in C++23)
#include <type_traits>
#include <new>
#include <cstdio>
#include <cstddef>

using buf = std::aligned_storage_t<16, 8>;
using uni = std::aligned_union_t<0, int, double>;

int main() {
    static_assert(sizeof(buf) >= 16);
    static_assert(alignof(buf) == 8);
    static_assert(sizeof(std::aligned_storage<8, 8>::type) >= 8);
    static_assert(sizeof(uni) >= sizeof(double));
    buf b;
    int* p = ::new (static_cast<void*>(&b)) int(42);
    std::printf("buf=%zu al=%zu uni=%zu val=%d\n", sizeof(buf), alignof(buf), sizeof(uni), *p);
    return 0;
}
