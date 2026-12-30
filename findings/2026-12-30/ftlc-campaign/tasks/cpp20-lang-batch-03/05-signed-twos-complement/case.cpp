#include <cstdio>
#include <cstring>
#include <limits>
#include <cstdint>
// P1236R1: signed integers are two's complement (C++20 mandates it, C++17 only permitted)
static_assert(static_cast<unsigned>(-1) == 0xFFFFFFFFu);
static_assert(static_cast<int>(0xFF) == 255);
static_assert(static_cast<unsigned char>(-1) == 0xFFu);
static_assert(static_cast<unsigned char>(-128) == 0x80u);
static_assert(static_cast<std::int8_t>(-1) == -1);
static_assert((-7 >> 1) == -4);                 // arithmetic shift right on negative
static_assert(std::numeric_limits<int>::digits == 31);
static_assert(std::numeric_limits<int>::is_modulo == false);
static_assert(~0 == -1);
static_assert(static_cast<std::uint32_t>(-1) + 1u == 0u);   // wraparound mod 2^N
int main() {
    int v = -2;
    unsigned char bytes[sizeof v];
    std::memcpy(bytes, &v, sizeof v);
    std::printf("%d %u %02x %02x %02x %02x %d\n", v, static_cast<unsigned>(v),
                bytes[0], bytes[1], bytes[2], bytes[3], -7 >> 1);
    return 0;
}
