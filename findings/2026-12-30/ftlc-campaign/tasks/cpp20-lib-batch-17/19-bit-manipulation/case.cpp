// Bit manipulation (P0553R4 / P0556R3 / P1956R1) — -std=c++20
#include <bit>
#include <cstdint>
#include <iostream>
#include <limits>
struct Flags { unsigned a : 3; unsigned b : 5; unsigned c : 8; };
enum class Color : unsigned char { red = 1, green = 2 };
int main() {
  // bit_cast: enum class <-> underlying, struct roundtrip, float -> uint32_t
  Color c = Color::green;
  unsigned char uc = std::bit_cast<unsigned char>(c);
  std::cout << "cast=" << (int)uc << "\n";
  Flags f{5, 17, 200};
  Flags g = std::bit_cast<Flags>(f);
  std::cout << "flags=" << g.a << "," << g.b << "," << g.c << " bytes=" << sizeof(Flags) << "\n";
  float fl = 1.0f; std::uint32_t bits = std::bit_cast<std::uint32_t>(fl);
  std::cout << "f32=" << std::hex << bits << std::dec << "\n";
  // rotl/rotr
  std::uint8_t x = 0x81;
  std::cout << "rot=" << (int)std::rotl(x, 1) << "," << (int)std::rotr(x, 1) << "," << std::hex << std::rotl(std::uint32_t(0x12345678), 8) << std::dec << "\n";
  // countl_zero / countl_one / countr_zero / countr_one / popcount
  std::cout << "cnt=" << std::countl_zero(std::uint32_t(1)) << "," << std::countl_one(std::uint32_t(~0u))
            << "," << std::countr_zero(std::uint32_t(8)) << "," << std::countr_one(std::uint32_t(7))
            << "," << std::popcount(std::uint32_t(0xF0F0)) << "\n";
  std::cout << "zero=" << std::countl_zero(std::uint32_t(0)) << "," << std::countr_zero(std::uint32_t(0))
            << "," << std::countl_one(std::uint32_t(0)) << "\n";
  // bit_ceil / bit_floor / bit_width / has_single_bit
  std::cout << "ceil=" << std::bit_ceil(17u) << " floor=" << std::bit_floor(17u)
            << " width=" << std::bit_width(17u) << " single=" << std::has_single_bit(16u) << std::has_single_bit(17u) << "\n";
  std::cout << "ceil1=" << std::bit_ceil(1u) << " floor0=" << std::bit_floor(0u) << " width0=" << std::bit_width(0u) << "\n";
  // signed input is rejected by the standard via unsigned requirements (test in neg file)
  return 0;
}
