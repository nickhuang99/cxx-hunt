// cpp23-lib-batch-18 / span::rbegin, span::crbegin  [C++20 <span> [span.iterators]]
#include <span>
#include <array>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <cstdio>
int main() {
  constexpr std::span<const char> code{"@droNE_T0P_w$s@s#_SECRET_a,p^42!"};
  auto hack = [](const unsigned O) { return O - 0141 < 120; };
  std::copy_if(code.rbegin(), code.rend(), std::ostream_iterator<const char>(std::cout), hack);
  std::cout << '\n';
  int a[]{1,2,3,4};
  std::span<int> sp(a);
  std::printf("rfirst=%d ", *sp.rbegin());
  const std::span<const int> csp(a);
  std::printf("crfirst=%d ", *csp.crbegin());
  std::printf("rdist=%td ", sp.rend() - sp.rbegin());
  std::span<int> empty;
  std::printf("empty_req=%d ", (int)(empty.rbegin() == empty.rend()));
  static constexpr char buf[]{'a','b','c'};
  constexpr std::span<const char, 3> cs(buf);
  static_assert(*cs.rbegin() == 'c');
  static_assert(*cs.crbegin() == 'c');
  std::reverse(sp.begin(), sp.end());
  std::printf("rev=%d,%d,%d,%d\n", a[0], a[1], a[2], a[3]);
}
