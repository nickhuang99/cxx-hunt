// negative probe: ranges::crbegin on a range whose begin()/end() are non-const
// ([range.access.cbegin]/[range.access.crbegin]): cbegin(t) is expression-equivalent to
// ranges::begin(static_cast<const T&>(t)); const MutOnly has no begin() -> ill-formed.
#include <ranges>
struct MutOnly {
  int d[2] = {1, 2};
  int* begin() { return d; }
  int* end() { return d + 2; }
};
int main() {
  MutOnly m;
  auto it = std::ranges::crbegin(m);
  (void)it;
  return 0;
}
