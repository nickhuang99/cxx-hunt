// header <cstddef> (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header.html
#include <cstddef>
#include <type_traits>
#include <cstdio>
int main(){ std::nullptr_t n = nullptr; (void)n; printf("%zu %d\n", sizeof(std::size_t), (int)std::is_same<std::nullptr_t, decltype(nullptr)>::value); return 0; }
