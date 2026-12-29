// P0035R4 Dynamic memory allocation for over-aligned data (FTM) — C++17
// Reference: cppreference language/new.html + language/aligned_storage / cpp/memory/new/operator_new; ISO N4659 [expr.new]
// Why: alignas over-aligned types allocated with plain new must actually get that alignment.
#include <iostream>
#include <cstdint>

struct alignas(64) Over {
  int v;
  Over() : v(7) {}
};

struct alignas(32) OverArr {
  long long v[4];
};

int main() {
  Over* p = new Over;
  OverArr* arr = new OverArr[3];
  int ok = (reinterpret_cast<std::uintptr_t>(p) % 64 == 0 &&
            reinterpret_cast<std::uintptr_t>(arr) % 32 == 0)
               ? 1
               : 0;
  std::cout << p->v << ' ' << sizeof(Over) << ' ' << sizeof(OverArr) << ' ' << ok << '\n';
  delete p;
  delete[] arr;
  return ok ? 0 : 1;
}
