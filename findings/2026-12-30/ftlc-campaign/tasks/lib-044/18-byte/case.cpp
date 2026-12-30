// std::byte (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/byte.html
#include <cstddef>
#include <cstdio>
int main(){ std::byte b{3}; printf("%d\n", (int)std::to_integer<unsigned>(b)); return 0; }
