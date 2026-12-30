// probe for 17: model trait — slide_view over a non-common forward base must NOT model common_range
// ([range.slide.view] end() returns sentinel when base is neither slide-caches-nothing nor common_range)
#include <ranges>
#include <cstddef>
#include <cstdio>
#include <type_traits>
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
  int xs[4]{1,2,3,4};
  FwdRange r{xs, xs+4};
  auto s = r | std::views::slide(2);
  using It = std::ranges::iterator_t<decltype(s)>;
  using Se = std::ranges::sentinel_t<decltype(s)>;
  std::printf("common=%d senti_is_iter=%d\n", (int)std::ranges::common_range<decltype(s)>, (int)std::is_same_v<It,Se>);
  return 0;
}
