#include <bit>
#include <cstdint>
#include <cstdio>
#include <array>
#include <type_traits>
int main(){
#ifdef __cpp_lib_byteswap
  std::printf("ftm=%ld\n",(long)__cpp_lib_byteswap);
#else
  std::printf("ftm=undef\n");
#endif
  std::printf("u16=%04x u32=%08x\n", (unsigned)std::byteswap((uint16_t)0x1234), (unsigned)std::byteswap((uint32_t)0x11223344u));
  std::printf("u64=%016llx\n",(unsigned long long)std::byteswap((uint64_t)0x0102030405060708ull));
  std::printf("i16=%04x i32=%08x\n",(unsigned)(uint16_t)std::byteswap((int16_t)0x1234),(unsigned)std::byteswap((int32_t)0x01020304));
  std::printf("char=%02x\n",(unsigned)(unsigned char)std::byteswap((unsigned char)0xAB));
  static_assert(std::byteswap((uint32_t)0x11223344u)==0x44332211u);
  static_assert(std::byteswap((uint8_t)0x5A)==0x5A);
  std::printf("constexpr_ok=1\n");
  uint32_t x=0xAABBCCDD; uint32_t y=std::byteswap(x);
  std::printf("roundtrip=%d\n",(int)(std::byteswap(y)==x));
  return 0;
}
