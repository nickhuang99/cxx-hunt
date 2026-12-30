// negative probe: cbegin requires ranges::begin on a const range
// (const/non-const range where begin() is not const-callable is not a range of const T)
#include <ranges>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }         // non-const only
  int* end() { return d + 2; }
};
int main() {
  MutOnly m;
  auto it = std::ranges::cbegin(m);  // const MutOnly& has no begin()
  (void)it;
  return 0;
}
