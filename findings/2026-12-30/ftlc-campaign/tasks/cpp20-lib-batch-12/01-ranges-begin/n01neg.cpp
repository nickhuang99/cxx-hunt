// negative probe: ranges::begin on an rvalue of a non-borrowed range (std::vector)
// [range.access.begin]: if the argument is an rvalue and enable_borrowed_range<remove_cv_t<T>> is false,
// the call is ill-formed. gcc/clang reject; expected ftlc reject.
#include <ranges>
#include <vector>
int main() {
  auto it = std::ranges::begin(std::vector<int>{1, 2, 3});
  (void)it;
  return 0;
}
