// repro_min: partial_ordering must NOT convert to weak_ordering (known #1295); int/bool conversions same family as 05
#include <compare>
int main() {
  std::weak_ordering w = std::partial_ordering::less;   // known #1295
  std::weak_ordering w2 = 5;                            // int->ordering (same family as 05)
  bool b = w; (void)b;                                  // ordering->bool (same family as 05)
  (void)w2; return 0;
}
