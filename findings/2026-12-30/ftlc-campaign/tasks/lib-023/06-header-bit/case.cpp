#include <bit>
#include <cstdint>
#include <cstdio>
#include <type_traits>
#include <limits>
enum class Mode : unsigned char { A = 1 };
struct S { uint16_t a; uint8_t b; };
int main(){
  std::printf("pop=%d %d %d\n", std::popcount(0xF0u), std::popcount(0ull), std::popcount(0xFFFFu));
  std::printf("leading=%d %d trailing=%d %d\n", std::countl_zero(1u), std::countl_zero(0u), std::countr_zero(8u), std::countr_one(7u));
  std::printf("l1=%d r1=%d\n", std::countl_one(0x80000000u), std::countr_one(0xFFu));
  std::printf("rotl=%u rotr=%u\n", std::rotl(0x80000001u, 1), std::rotr(1u, 1));
  std::printf("bitswap=%u %u\n", std::bit_cast<unsigned>(1.0f), std::bit_cast<int>(1.0f));
  S s; s.a = 0x1234; s.b = 0x56;
  std::printf("ceil=%u floor=%u pow2=%d\n", std::bit_ceil(5u), std::bit_floor(5u), (int)std::has_single_bit(8u));
  std::printf("width=%d %d sizeof=%zu\n", std::bit_width(5u), std::bit_width(0u), sizeof(std::bit_cast<double>(1ull)));
  std::printf("endian=%d\n", (int)std::endian::little == (int)std::endian::native);
  constexpr unsigned v = 1; static_assert(std::rotl(v, 0) == 1 && std::bit_ceil(5u) == 8u && std::popcount(7u) == 3u);
  std::printf("uint128=%d\n", (int)(std::bit_width(0xFFFFFFFFFFFFFFFFull)));
  Mode m = Mode::A; std::printf("enum=%u\n", std::bit_cast<unsigned char>(m));
}
