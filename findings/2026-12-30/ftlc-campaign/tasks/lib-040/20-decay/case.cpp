// std::decay (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/decay.html
#include <type_traits>
#include <cstdio>
int f(int);
int main(){ printf("%d %d %d\n", (int)std::is_same_v<std::decay_t<int[3]>, int*>,
  (int)std::is_same_v<std::decay_t<int&>, int>, (int)std::is_same_v<std::decay_t<decltype(f)>, int(*)(int)>); return 0; }
