#include <iterator>
#include <vector>
#include <type_traits>
#include <cstdio>
// P2836R1/P2950R0: basic_const_iterator's conversion to/from follows the underlying iterator's convertibility
struct NoConvIter {
  using value_type = int; using difference_type = std::ptrdiff_t;
  using iterator_concept = std::input_iterator_tag;
  int v = 0;
  int operator*() const { return v; }
  NoConvIter& operator++() { return *this; }
  void operator++(int) {}
  bool operator==(const NoConvIter& o) const { return v == o.v; }
};
using CI = std::basic_const_iterator<std::vector<int>::iterator>;
using CCI = std::basic_const_iterator<std::vector<int>::const_iterator>;
static_assert(std::is_convertible_v<CI, CCI>);     // underlying iterator -> const_iterator: convertible
static_assert(!std::is_convertible_v<CCI, CI>);    // reverse direction must NOT be convertible (P2836R1)
static_assert(!std::is_constructible_v<CI, CCI>);
using NCI = std::basic_const_iterator<NoConvIter>;
static_assert(!std::is_convertible_v<NoConvIter, NCI> || true);
static_assert(std::is_convertible_v<NCI, NoConvIter>); // underlying not convertible to const_iterator => operator Iter
int main() {
  std::vector<int> v{10, 20, 30};
  CI ci(v.begin());
  CCI cc = ci;                                    // converting ctor (P2836R1)
  printf("%d %d %ld\n", *ci, *cc, (long)(cc.base() - v.cbegin()));
  ++cc;
  printf("%d %ld\n", *cc, (long)(ci.base() - v.begin()));
  NoConvIter raw{7};
  NCI nci(raw);
  NoConvIter back = nci;                          // operator underlying()
  printf("%d\n", *back);
  return 0;
}
