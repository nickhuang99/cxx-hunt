// P0212R1 [[maybe_unused]] attribute — C++17
// Reference: cppreference language/attributes/maybe_unused.html; ISO N4659 [dcl.attr.unused]
// Why: suppress unused-entity warnings for entities that exist for documentation/ABI/assert reasons.
#include <iostream>

[[maybe_unused]] int global_flag = 5;

[[maybe_unused]] static int helper_unused(int x) { return x + 1; }

struct Reserved {
  [[maybe_unused]] int pad;
};

int main(int argc, char** argv) {
  [[maybe_unused]] int unused_local = 42;
  [[maybe_unused]] auto lam = [](int v) { return v + 1; };
  int used = 3;
  (void)argv;
  std::cout << used + global_flag << ' ' << argc << ' ' << (int)sizeof(Reserved) << '\n';
  return 0;
}
