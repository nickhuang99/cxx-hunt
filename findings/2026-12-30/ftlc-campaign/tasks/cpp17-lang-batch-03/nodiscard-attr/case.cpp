// P0189R1 [[nodiscard]] attribute — C++17
// Reference: cppreference language/attributes/nodiscard.html; ISO N4659 [dcl.attr.nodiscard]
// Why: warn when a return value whose computation has effects (error code / handle) is silently discarded.
#include <iostream>

[[nodiscard]] int compute(int x) { return x * 3; }

struct [[nodiscard]] Handle {
  int id;
};

[[nodiscard]] Handle make_handle(int i) { return Handle{i}; }

int main() {
  int a = compute(4);              // used: no warning
  Handle h = make_handle(7);       // used: no warning
  (void)compute(1);                // explicit discard: no warning
  compute(2);                      // nodiscard violation: warning only, still compiles
  Handle h2 = make_handle(8);
  (void)h2;
  std::cout << a << ' ' << h.id << '\n';
  return 0;
}
