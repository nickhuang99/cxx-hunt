// std::result_of (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/types/result_of.html
#include <type_traits>
#include <cstdio>
struct F { int operator()(int) const; };
int main(){ printf("%d %d %d\n", (int)std::is_same<std::result_of<F(int)>::type, int>::value,
  (int)std::is_same<std::invoke_result_t<F, int>, int>::value,
  (int)std::is_same<std::result_of_t<F(double)>, int>::value); return 0; }
