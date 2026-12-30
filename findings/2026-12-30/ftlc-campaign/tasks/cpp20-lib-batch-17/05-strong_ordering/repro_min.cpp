// repro_min: comparison category types must NOT convert to bool / int (C++20 [cmp.categories])
#include <compare>
int main() {
  std::strong_ordering s = std::strong_ordering::less;
  int i = s;          // gcc/clang: ill-formed; ftlc: accepted (i == -1)
  bool b = s;         // gcc/clang: ill-formed; ftlc: accepted (true)
  std::strong_ordering s2 = 5;  // gcc/clang: ill-formed; ftlc: accepted
  return (i == -1 && b && (s2 == 0)) ? 0 : 1;
}
