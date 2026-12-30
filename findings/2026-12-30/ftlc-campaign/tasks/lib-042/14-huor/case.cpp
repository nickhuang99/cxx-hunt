// std::has_unique_object_representations (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/has_unique_object_representations.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d %d\n", (int)std::has_unique_object_representations<int>::value,
  (int)std::has_unique_object_representations<float>::value, (int)std::has_unique_object_representations<bool>::value,
  (int)std::has_unique_object_representations<unsigned char>::value); return 0; }
