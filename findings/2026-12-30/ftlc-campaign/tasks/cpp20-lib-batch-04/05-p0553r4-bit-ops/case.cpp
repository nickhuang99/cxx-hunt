// P0553R4 Bit operations: rotl, rotr, countl_zero, countl_one, countr_zero, countr_one, popcount
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/bit_rotate.html & bit_width/popcount/count
// Why: portable, branch-free bit manipulation usable in constexpr.
#include <bit>
#include <cstdint>
#include <type_traits>
#include <cstdio>

static_assert(std::rotl(std::uint8_t(0x81), 1) == 0x03);
static_assert(std::rotr(std::uint8_t(0x81), 1) == 0xC0);
static_assert(std::countl_zero(std::uint8_t(0x10)) == 3);
static_assert(std::countr_zero(std::uint8_t(0x10)) == 4);
static_assert(std::countl_one(std::uint8_t(0x80)) == 1);
static_assert(std::countr_one(std::uint8_t(0x0F)) == 4);
static_assert(std::popcount(std::uint16_t(0x5555)) == 8);
static_assert(std::has_single_bit(std::uint32_t(8)));
static_assert(!std::has_single_bit(0u));
static_assert(std::bit_width(0u) == 0);
static_assert(std::bit_width(std::uint8_t(8)) == 4);
static_assert(std::bit_ceil(std::uint32_t(5)) == 8);
static_assert(std::bit_floor(std::uint32_t(5)) == 4);

int main() {
    using U = unsigned long long;
    constexpr U all = ~U(0);
    constexpr U one = 1;
    printf("%llx %llx\n", (unsigned long long)std::rotl(one, 1), (unsigned long long)std::rotr(one, 1));
    // boundary: shift >= width is reduced mod width
    printf("%llx %llx\n", (unsigned long long)std::rotl(0x123456789ABCDEF0ULL, 64),
                           (unsigned long long)std::rotl(0x123456789ABCDEF0ULL, 0));
    printf("%d %d %d %d\n", (int)std::countl_zero(all), (int)std::countl_zero(one),
                            (int)std::countr_one(all), (int)std::popcount(all));
    // return types are int; shift amount type
    static_assert(std::is_same_v<decltype(std::countl_zero(std::uint8_t(1))), int>);
    static_assert(std::is_same_v<decltype(std::rotl(std::uint8_t(1), 1)), std::uint8_t>);
    // boundary: 0 for popcount, countl_zero, countr_zero{0}=width
    printf("%d %d %d\n", (int)std::popcount(0u), (int)std::countl_zero(std::uint32_t(0)),
                           (int)std::countr_zero(std::uint32_t(0)));
    // boundary: bit_floor(0)==0, bit_ceil of huge => 0 undefined (avoid)
    printf("%u %u\n", (unsigned)std::bit_floor(0u), (unsigned)std::bit_width(std::uint32_t(0x80000000u)));
    return 0;
}
