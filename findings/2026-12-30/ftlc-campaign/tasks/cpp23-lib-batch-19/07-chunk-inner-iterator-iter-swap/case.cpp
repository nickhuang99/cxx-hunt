// cpp23-lib-batch-19 / iter_swap (chunk_view::inner-iterator)
// page: ranges/chunk view/inner iterator/iter swap | C++23 | paper: P2442R1
#include <ranges>
#include <vector>
#include <cstdio>
#include <utility>
int main(){
  // custom single-pass input_range with mutable references (indirectly_swappable)
  struct IR {
    char* p; char* e;
    struct It {
      using value_type = char; using difference_type = std::ptrdiff_t;
      using iterator_concept = std::input_iterator_tag;
      char* p{};
      char& operator*() const { return *p; }
      It& operator++() { ++p; return *this; }
      void operator++(int) { ++p; }
      bool operator==(const It& o) const { return p == o.p; }
    };
    It begin() const { return {p}; } It end() const { return {e}; }
  };
  char buf[10] = {'A','B','C','D','E','F','G','H','I','J'};
  IR r{buf, buf+10};
  auto ch = r | std::views::chunk(4);
  auto outer = ch.begin();
  auto blk = *outer;
  auto i1 = blk.begin(); auto i2 = blk.begin(); ++i2;
  std::ranges::iter_swap(i1, i2);
  std::printf("swapped=%c%c buf=%c%c\n", *i1, *i2, buf[0], buf[1]);
  return 0;
}
