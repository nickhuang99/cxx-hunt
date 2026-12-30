// P1272R4 std::byteswap
#include <bit>
#include <cstdint>
#include <cstdio>
#include <array>
int main() {
    constexpr std::uint16_t h = std::byteswap(std::uint16_t(0x1234));
    static_assert(h == 0x3412);
    constexpr std::uint32_t w = std::byteswap(std::uint32_t(0x12345678));
    static_assert(w == 0x78563412);
    std::printf("%04x %08x %016llx\n", (unsigned)h, (unsigned)w,
                (unsigned long long)std::byteswap(std::uint64_t(0x0102030405060708ULL)));
    // byteswap on signed types is permitted since C++23
    std::printf("%d\n", (int)std::byteswap(std::int16_t(0x0102)) == (int)std::int16_t(0x0201));
}
