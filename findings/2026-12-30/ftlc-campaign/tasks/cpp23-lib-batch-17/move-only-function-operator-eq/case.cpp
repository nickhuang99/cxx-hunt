// cpp23-lib-batch-17 / operator==(move_only_function, nullptr_t) (P0288R9 [func.wrap.move.over] utility/functional/move only function/operator==)
#include <functional>
#include <cstdio>
using F = std::move_only_function<void(int) const>;
int main() {
  F empty;
  F full = [](int) {};
  int a = (empty == nullptr), b = (full == nullptr), c = (nullptr == empty), d = (full != nullptr);
  std::printf("empty_eq=%d full_eq=%d null_eq=%d ne=%d bool=%d\n", a, b, c, d, (int)(bool)full);
  full = nullptr;
  std::printf("after_null=%d\n", (int)(full == nullptr));
}
