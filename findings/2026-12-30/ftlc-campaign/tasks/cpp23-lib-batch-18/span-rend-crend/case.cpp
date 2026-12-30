// cpp23-lib-batch-18 / span::rend, span::crend  [C++20 <span> [span.iterators]]
#include <span>
#include <array>
#include <string_view>
#include <algorithm>
#include <iterator>
#include <iostream>
#include <cstdio>
int main() {
  constexpr std::string_view bars[]{"a","b","c","d"};
  auto ascending = [](std::span<const std::string_view> data, const std::string_view term){
    std::for_each(data.begin(), data.end(), [](const std::string_view x){ std::cout << x << ' '; });
    std::cout << term;
  };
  auto descending = [](std::span<const std::string_view> data, const std::string_view term){
    std::for_each(data.rbegin(), data.rend(), [](const std::string_view x){ std::cout << x << ' '; });
    std::cout << term;
  };
  ascending(bars, " "); descending(bars, "\n");
  int a[]{1,2,3};
  std::span<int> sp(a);
  std::printf("rlast=%d ", *(sp.rend() - 1));
  const std::span<const int> csp(a);
  std::printf("crlast=%d ", *(csp.crend() - 1));
  std::span<int> empty;
  std::printf("empty=%d", (int)(empty.crend() == empty.rbegin()));
  static constexpr char buf[]{'a','b','c'};
  constexpr std::span<const char, 3> cs(buf);
  static_assert(cs.rend() - cs.rbegin() == 3);
  static_assert(*(cs.rend() - 1) == 'a');
  std::printf(" ce=%d\n", (int)(cs.crend() == cs.rend()));
}
