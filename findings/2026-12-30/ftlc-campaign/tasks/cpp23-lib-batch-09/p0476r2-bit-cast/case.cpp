#include <bit>
#include <cstdint>
#include <cstdio>
#include <array>
int main(){
#ifndef __cpp_lib_bit_cast
  std::printf("ftm=undef\n");
#else
  std::printf("ftm=%ld\n",(long)__cpp_lib_bit_cast);
#endif
  float f = std::bit_cast<float>((uint32_t)0x3f800000);
  std::printf("f=%.1f\n", f);
  uint32_t back = std::bit_cast<uint32_t>(f);
  std::printf("back=%08x\n", back);
  double d = std::bit_cast<double>((uint64_t)0x400921fb54442d18ull);
  std::printf("d=%.6f\n", d);
  static_assert(std::bit_cast<uint32_t>(1.0f) == 0x3f800000u);
  static_assert(std::bit_cast<float>((uint32_t)0x3f800000u) == 1.0f);
  std::array<std::byte,4> arr{std::byte{0x44},std::byte{0x33},std::byte{0x22},std::byte{0x11}};
  std::printf("arr=%08x\n", std::bit_cast<uint32_t>(arr));
  std::printf("constexpr_ok=1\n");
  return 0;
}
