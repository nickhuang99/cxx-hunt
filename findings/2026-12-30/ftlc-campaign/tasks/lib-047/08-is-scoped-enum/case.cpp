// std::is_scoped_enum (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/is_scoped_enum.html
#include <type_traits>
#include <cstdio>
enum class E { A }; enum U { B };
int main(){ printf("%d %d\n", (int)std::is_scoped_enum<E>::value, (int)std::is_scoped_enum<U>::value); return 0; }
