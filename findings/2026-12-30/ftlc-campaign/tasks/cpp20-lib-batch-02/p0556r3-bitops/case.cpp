#include <bit>
#include <cstdint>
#include <iostream>

static_assert(std::has_single_bit(64u));
static_assert(!std::has_single_bit(0u) && !std::has_single_bit(3u));
static_assert(std::bit_width(0u) == 0 && std::bit_width(8u) == 4 && std::bit_width(255u) == 8);
static_assert(std::bit_floor(10u) == 8u && std::bit_floor(0u) == 0u);
static_assert(std::bit_ceil(10u) == 16u && std::bit_ceil(8u) == 8u && std::bit_ceil(0u) == 1u);
static_assert(std::bit_width(std::uint64_t{1} << 63) == 64);

int main() {
    for (unsigned v : {0u, 1u, 7u, 8u, 9u, 0x80000000u}) {
        std::cout << v << ":" << std::has_single_bit(v) << "," << std::bit_width(v) << ","
                  << std::bit_floor(v) << "," << std::bit_ceil(v) << " ";
    }
    std::cout << "\n";
    return 0;
}
