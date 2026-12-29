// P0028R4 Using attribute namespaces without repetition — C++17
// Reference: cppreference language/attributes.html (syntax [[using namespace : attribute-list]]); ISO N4659 [dcl.attr.grammar]
// Why: avoid repeating vendor namespace prefixes when combining several attributes from one namespace.
#include <iostream>

[[using gnu: always_inline]] inline int add1(int x) { return x + 1; }

[[using gnu: noinline]] int mul2(int x) { return x * 2; }

[[using gnu: unused]] int unused_x = 9;

[[using gnu: unused]] static int unused_fn(int v) { return v; }

int main() {
  [[using gnu: unused]] int local_unused = 1;
  std::cout << add1(4) << ' ' << mul2(5) << '\n';
  return 0;
}
