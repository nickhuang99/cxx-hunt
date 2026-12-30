#include <bit>
#include <cstdint>
#include <array>
#include <iostream>

struct Bytes { unsigned char b[4]; };

constexpr float kOne = 1.0f;
constexpr std::uint32_t bits = std::bit_cast<std::uint32_t>(kOne);
static_assert(bits == 0x3f800000u, "IEEE-754 float 1.0f bits");
static_assert(std::bit_cast<float>(0x3f800000u) == 1.0f);

int main() {
    double d = -2.5;
    auto u = std::bit_cast<std::uint64_t>(d);
    double back = std::bit_cast<double>(u);
    Bytes b = std::bit_cast<Bytes>(std::uint32_t{0x11223344u});
    std::cout << std::hex << u << " " << std::dec << (back == d)
              << " " << std::hex << unsigned(b.b[0]) << "," << unsigned(b.b[3]) << "\n";
    return 0;
}
