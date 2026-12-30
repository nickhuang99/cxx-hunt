// std::bad_array_new_length (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/memory/new/bad_array_new_length.html
#include <new>
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::is_base_of<std::bad_alloc, std::bad_array_new_length>::value,
  (int)std::is_default_constructible<std::bad_array_new_length>::value); return 0; }
