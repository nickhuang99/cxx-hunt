// N4280 — std::size / std::empty / std::data (non-member container access).
#include <array>
#include <cstdio>
#include <deque>
#include <forward_list>
#include <initializer_list>
#include <iterator>
#include <list>
#include <map>
#include <string>
#include <vector>

int main() {
  int carr[4] = {1, 2, 3, 4};
  const int ccarr[3] = {5, 6, 7};
  std::vector<int> v{1, 2, 3};
  std::vector<int> ve;
  std::array<int, 2> a{{9, 8}};
  std::string s = "hello";
  std::map<int, int> m{{1, 10}, {2, 20}};
  std::list<int> l;
  std::initializer_list<int> il{4, 5, 6, 7, 8};
  const auto& vc = v;

  static_assert(noexcept(std::size(carr)), "size is noexcept");
  static_assert(noexcept(std::empty(ve)), "empty is noexcept");
  static_assert(noexcept(std::data(carr)), "data is noexcept");
  static_assert(std::is_same<decltype(std::data(ccarr)), const int*>::value, "const array -> const int*");
  static_assert(std::is_same<decltype(std::data(carr)), int*>::value, "array -> int*");
  static_assert(std::is_same<decltype(std::size(ccarr)), std::size_t>::value, "size returns size_t");

  std::printf("carr=%zu/%d carr_data=%d ccarr=%zu/%d v=%zu/%d ve=%zu/%d a=%zu/%d s=%zu/%d m=%zu/%d l=%zu/%d il=%zu dvc=%d\n",
              std::size(carr), (int)std::empty(carr), std::data(carr)[2],
              std::size(ccarr), (int)std::empty(ccarr),
              std::size(v), (int)std::empty(v),
              std::size(ve), (int)std::empty(ve),
              std::size(a), std::data(a)[1],
              std::size(s), (int)std::empty(s),
              std::size(m), (int)std::empty(m),
              std::size(l), (int)std::empty(l),
              std::size(il), *std::data(vc));
  return 0;
}
