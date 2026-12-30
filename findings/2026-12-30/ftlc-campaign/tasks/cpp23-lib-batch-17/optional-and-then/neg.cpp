// neg case ([optional.monadic]/2,5): callable MUST return an optional specialization -> ill-formed in N4950.
// gcc/clang cc=1 (static_assert), ftlc cc=0 and prints 42 -> known #1048 part 2 (no new issue).
#include <optional>
#include <cstdio>
int main() {
  std::optional<int> o(42);
  auto r = o.and_then([](int v) { return v; });
  std::printf("%d\n", r);
}
