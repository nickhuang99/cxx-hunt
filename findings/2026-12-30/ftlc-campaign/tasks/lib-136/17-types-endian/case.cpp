#include <bit>
#include <cstdio>
int main(){
  static_assert(std::endian::native != std::endian::little || std::endian::native != std::endian::big);
  std::printf("native_is_one=%d little_ne_big=%d\n",
              (int)(std::endian::native == std::endian::little || std::endian::native == std::endian::big),
              (int)(std::endian::little != std::endian::big));
}
