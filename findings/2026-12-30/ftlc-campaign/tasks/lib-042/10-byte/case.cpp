// std::byte (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/byte.html
#include <cstddef>
#include <cstdio>
int main(){ std::byte b{0x0f}; std::byte c = b << 4; std::byte d = b | std::byte{0x10};
  printf("%d %d %d\n", (int)std::to_integer<int>(b), (int)std::to_integer<int>(c), (int)std::to_integer<int>(d)); return 0; }
