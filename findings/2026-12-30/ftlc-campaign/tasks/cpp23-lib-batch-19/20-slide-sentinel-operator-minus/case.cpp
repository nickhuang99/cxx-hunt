// cpp23-lib-batch-19 / operator- (slide_view::sentinel)
// page: ranges/slide view/sentinel/operator- | C++23 | paper: P2442R1
#include <ranges>
#include <cstddef>
#include <cstdio>
// Random-access range with a NON-common sentinel: sentinel_t != iterator_t and
// sized_sentinel_for<sentinel_t, iterator_t> holds.  [range.slide.sentinel] operator-
// requires std::sized_sentinel_for<ranges::sentinel_t<V>, ranges::iterator_t<V>> and
// returns x.last_ele_ - y.end_ (and y.end_ - x.last_ele_).
struct RASent {
  struct It {
    int* p;
    using value_type = int; using difference_type = std::ptrdiff_t;
    using iterator_concept = std::random_access_iterator_tag;
    int& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    It operator++(int) { It t = *this; ++p; return t; }
    It& operator--() { --p; return *this; }
    It operator--(int) { It t = *this; --p; return t; }
    It& operator+=(std::ptrdiff_t n) { p += n; return *this; }
    It& operator-=(std::ptrdiff_t n) { p -= n; return *this; }
    friend It operator+(It i, std::ptrdiff_t n) { return {i.p + n}; }
    friend It operator+(std::ptrdiff_t n, It i) { return {i.p + n}; }
    friend It operator-(It i, std::ptrdiff_t n) { return {i.p - n}; }
    friend std::ptrdiff_t operator-(const It& a, const It& b) { return a.p - b.p; }
    int& operator[](std::ptrdiff_t n) const { return p[n]; }
    bool operator==(const It& o) const { return p == o.p; }
    auto operator<=>(const It&) const = default;
  };
  struct Se { int* e; };
  friend bool operator==(const It& i, const Se& s) { return i.p == s.e; }
  friend bool operator==(const Se& s, const It& i) { return i.p == s.e; }
  friend long operator-(const Se& s, const It& i) { return s.e - i.p; }
  friend long operator-(const It& i, const Se& s) { return i.p - s.e; }
  int* b; int* e;
  It begin() const { return {b}; }
  Se end() const { return {e}; }
};
int main(){
  std::printf("ra=%d common=%d ss=%d\n", (int)std::ranges::random_access_range<RASent>,
              (int)std::ranges::common_range<RASent>, (int)std::sized_sentinel_for<RASent::Se, RASent::It>);
  int xs[7]{1,2,3,4,5,6,7};
  RASent r{xs, xs+7};
  auto sl = r | std::views::slide(3);           // 7 elements, width 3 -> 5 windows
  // iterator - sentinel and sentinel - iterator ([range.slide.sentinel])
  std::printf("it_minus_se=%ld se_minus_it=%ld eq=%d\n",
              (long)(sl.begin() - sl.end()), (long)(sl.end() - sl.begin()), (int)(sl.begin() == sl.end()));
  auto it = sl.begin(); ++it;
  std::printf("it2_minus_se=%ld\n", (long)(it - sl.end()));
  // boundary: last window's iterator is exactly 1 window before the sentinel
  auto last = sl.begin() + 4;
  std::printf("last_minus_se=%ld end_eq=%d rewind_se=%ld\n",
              (long)(last - sl.end()), (int)(last + 1 == sl.end()), (long)(sl.end() - last));
  return 0;
}
