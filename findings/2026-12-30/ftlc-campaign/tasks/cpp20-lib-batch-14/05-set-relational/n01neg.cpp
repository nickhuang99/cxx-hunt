#include <set>
int main() {
  // set with a different key_compare is a different type: cross-type comparison must be rejected
  std::set<int, std::greater<int>> a{1, 2};
  std::set<int, std::less<int>> b{1, 2};
  bool r = (a == b);
  (void)r;
  return 0;
}
