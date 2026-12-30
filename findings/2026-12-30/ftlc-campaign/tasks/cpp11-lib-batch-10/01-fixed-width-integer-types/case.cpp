// Fixed width integer types (C++11, <cstdint>) — cppreference: cpp/types/integer
// 引入动机：C++11 之前无法保证整型宽度，<cstdint> 提供精确/最小/最快宽度整型与极限宏。
#include <cstdint>
#include <cstddef>
#include <climits>
#include <cstdio>
#include <type_traits>

static_assert(sizeof(int8_t) == 1, "int8_t");
static_assert(sizeof(int16_t) == 2, "int16_t");
static_assert(sizeof(int32_t) == 4, "int32_t");
static_assert(sizeof(int64_t) == 8, "int64_t");
static_assert(sizeof(uint8_t) == 1 && sizeof(uint16_t) == 2 && sizeof(uint32_t) == 4 && sizeof(uint64_t) == 8, "unsigned exact");
static_assert(sizeof(intptr_t) == sizeof(void *), "intptr_t holds pointer");
static_assert(sizeof(uintptr_t) == sizeof(void *), "uintptr_t holds pointer");
static_assert(sizeof(intmax_t) >= sizeof(long long), "intmax_t widest");
static_assert(std::is_signed<int8_t>::value && std::is_unsigned<uint8_t>::value, "sign");
static_assert(std::is_integral<int64_t>::value && std::is_integral<uint64_t>::value, "integral");
static_assert(std::is_same<int_least8_t, std::conditional<sizeof(int8_t) >= 1, int_least8_t, int_least8_t>::type>::value, "least exists");

int main() {
    // 精确宽度：极限宏
    std::printf("int8 %d %d\n", (int)INT8_MIN, (int)INT8_MAX);
    std::printf("int16 %d %d\n", (int)INT16_MIN, (int)INT16_MAX);
    std::printf("int32 %ld %ld\n", (long)INT32_MIN, (long)INT32_MAX);
    std::printf("int64 %lld %lld\n", (long long)INT64_MIN, (long long)INT64_MAX);
    std::printf("uint32_max %lu\n", (unsigned long)UINT32_MAX);
    std::printf("uint64_max %llu\n", (unsigned long long)UINT64_MAX);
    // 最小宽度与最快宽度：至少达到指定宽度
    std::printf("least %d %d %d %d\n", (int)sizeof(int_least8_t), (int)sizeof(int_least16_t), (int)sizeof(int_least32_t), (int)sizeof(int_least64_t));
    std::printf("fast %d %d %d %d\n", (int)sizeof(int_fast8_t), (int)sizeof(int_fast16_t), (int)sizeof(int_fast32_t), (int)sizeof(int_fast64_t));
    static_assert(sizeof(int_least8_t) >= 1 && sizeof(int_least16_t) >= 2 && sizeof(int_least32_t) >= 4 && sizeof(int_least64_t) >= 8, "least width");
    static_assert(sizeof(int_fast8_t) >= 1 && sizeof(int_fast16_t) >= 2 && sizeof(int_fast32_t) >= 4 && sizeof(int_fast64_t) >= 8, "fast width");
    // intmax_t / uintmax_t
    std::printf("max %lld %llu\n", (long long)INTMAX_MAX, (unsigned long long)UINTMAX_MAX);
    static_assert(INTMAX_MAX >= INT64_MAX && UINTMAX_MAX >= UINT64_MAX, "max holds 64-bit");
    // 宏常量 INTn_C / UINTn_C
    std::int64_t a = INT64_C(9000000000000);
    std::uint64_t b = UINT64_C(18000000000000000000);
    std::printf("c_macro %lld %llu\n", (long long)a, (unsigned long long)b);
    static_assert(INT8_C(127) == 127 && UINT8_C(255) == 255, "n_C macros");
    // 有符号/无符号换算与大小
    int8_t s8 = -1; uint8_t u8 = 255;
    std::printf("conv %d %u %d\n", (int)s8, (unsigned)u8, (int)(int8_t)(u8 - 254));
    // 边界：UINT8_MAX + 1 宽度提升到 int
    std::printf("promo %d\n", (int)(uint8_t)(UINT8_MAX + 1));
    // PTRDIFF_MAX / SIZE_MAX (C99-backed macros in <cstdint>)
    std::printf("size %d\n", (int)(SIZE_MAX >= (uint64_t)UINT32_MAX));
    return 0;
}
