// cpp23-lib-batch-19 / operator== (slide_view::sentinel)
// page: ranges/slide view/sentinel/operator cmp | C++23 | paper: P2442R1
#include <ranges>
#include <cstddef>
#include <cstdio>
// Non-common forward range: sentinel_t != iterator_t, so slide_view::end() returns slide_view::sentinel
// ([range.slide.view] end(): else return sentinel(ranges::end(base_))).
struct FwdRange {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::forward_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    bool operator==(const It& o) const { return p == o.p; }
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
};
int main(){
  int xs[7]{1,2,3,4,5,6,7};
  FwdRange r{xs, xs+7};
  auto sl = r | std::views::slide(3);
  auto it = sl.begin();
  auto se = sl.end();
  // [range.slide.sentinel] friend operator==(const iterator& x, const sentinel& y): x.last_ele_ == y.end_
  std::printf("it_sent_eq=%d\n", (int)(it == se));
  int n=0; for (auto i2 = sl.begin(); i2 != sl.end(); ++i2) ++n;
  std::printf("n=%d nonempty=%d\n", n, (int)!sl.empty());
  // walk to the end and confirm the sentinel compares equal there
  auto it3 = sl.begin();
  for (int k = 0; k < 5; ++k) ++it3;   // 7 elements, width 3 -> 5 windows
  std::printf("last_eq=%d\n", (int)(it3 == se));
  return 0;
}
