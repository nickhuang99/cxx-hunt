// neg case ([optional.monadic]/7-8,10-11): U = remove_cv_t<invoke_result_t<F,T&>> must be a non-array
// object type; a reference result is ill-formed in C++23. gcc/clang cc=1, ftlc cc=0 prints 42 -> known #1048 part 3.
#include <optional>
#include <cstdio>
int main() {
  std::optional<int> o(42);
  auto r = o.transform([](int& x) -> int& { return x; });
  std::printf("%d\n", *r);
}
