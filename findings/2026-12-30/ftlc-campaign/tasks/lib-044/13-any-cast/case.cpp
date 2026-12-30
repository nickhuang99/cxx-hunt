// std::any_cast (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/utility/any/any_cast.html
#include <any>
#include <cstdio>
int main(){ std::any a = 5; int* p = std::any_cast<int>(&a);
  bool threw = false; try { std::any_cast<double>(a); } catch (const std::bad_any_cast&) { threw = true; }
  printf("%d %d\n", p ? *p : -1, (int)threw); return 0; }
