#include <algorithm>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2}, d{1, 2, 3};
  printf("%d %d %d %d\n",
    (int)std::ranges::lexicographical_compare(a, b),
    (int)std::ranges::lexicographical_compare(b, a),
    (int)std::ranges::lexicographical_compare(c, d),
    (int)std::ranges::lexicographical_compare(a, d));
  // projection: compare negated values -> b < a
  auto neg = [](int x) { return -x; };
  printf("%d %d\n",
    (int)std::ranges::lexicographical_compare(a, b, std::ranges::less{}, neg, neg),
    (int)std::ranges::lexicographical_compare(b, a, std::ranges::less{}, neg, neg));
  // four-iterator overload on raw pointers
  const char* s1 = "abc"; const char* s2 = "abd";
  printf("%d\n", (int)std::ranges::lexicographical_compare(s1, s1 + 3, s2, s2 + 3));
}
