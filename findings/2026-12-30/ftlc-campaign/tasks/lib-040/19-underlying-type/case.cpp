// std::underlying_type (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/underlying_type.html
#include <type_traits>
#include <cstdio>
enum class E : unsigned char { A };
int main(){ printf("%d %d\n", (int)sizeof(std::underlying_type_t<E>), (int)std::is_same_v<std::underlying_type_t<E>, unsigned char>); return 0; }
