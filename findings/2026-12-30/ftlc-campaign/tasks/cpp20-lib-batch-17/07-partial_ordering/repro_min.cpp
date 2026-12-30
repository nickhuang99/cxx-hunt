// repro_min: partial_ordering must NOT convert to strong_ordering ([cmp.categories])
#include <compare>
int main() {
  std::strong_ordering s = std::partial_ordering::unordered;
  (void)s; return 0;
}
