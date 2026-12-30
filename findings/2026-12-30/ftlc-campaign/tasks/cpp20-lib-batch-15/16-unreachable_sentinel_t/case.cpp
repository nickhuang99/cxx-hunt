#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// unreachable_sentinel_t: upper bound of an unbounded interval; operator== is false for any weakly_incrementable.
constexpr std::size_t mystrlen(const char* s) {
  return std::ranges::find(s, std::unreachable_sentinel, '\0') - s;
}
constexpr std::size_t find_first(const char* haystack, const char* needle) {
  const char* needle_end = needle + mystrlen(needle);
  auto found = std::ranges::search(haystack, std::unreachable_sentinel, needle, needle_end);
  return found.begin() - haystack;
}
int main(){
  int a[3] = {1,2,3};
  int* p = a;
  std::printf("eq=%d eq2=%d len=%ld first=%ld\n",
    (int)(std::unreachable_sentinel == p), (int)(p == std::unreachable_sentinel),
    (long)mystrlen("The quick brown fox"), (long)find_first("unsigned short int", "short"));
  static_assert(std::unreachable_sentinel == p == false);
  static_assert(mystrlen("abc") == 3);
  static_assert(find_first("unsigned short int", "short") == 9);
  return 0;
}
