// reference_wrapper comparison (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/functional/reference_wrapper/operator_cmp.html
#include <functional>
#include <cstdio>
int main(){ int x = 3, y = 3; std::reference_wrapper<int> a(x), b(y);
  printf("%d\n", (int)(a.get() == b.get())); return 0; }
