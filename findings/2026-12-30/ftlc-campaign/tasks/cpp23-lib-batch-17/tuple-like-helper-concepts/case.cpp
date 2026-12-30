// cpp23-lib-batch-17 / tuple-like / pair-like helper concepts (exposition-only) (P2165R4 [tuple-like] utility/tuple Helper concepts)
#include <tuple>
#include <utility>
#include <array>
#include <ranges>
#include <string>
#include <type_traits>
#include <cstdio>
template <class T, class = void> struct is_tuple_like : std::false_type {};
template <class T> struct is_tuple_like<T, std::void_t<decltype(std::tuple_size<std::remove_cvref_t<T>>::value)>> : std::true_type {};
int main() {
  static_assert(std::tuple_size_v<std::pair<int,int>> == 2);                 // pair-like
  static_assert(std::tuple_size_v<std::array<int,3>> == 3);                  // tuple-like, not pair-like
  static_assert(std::tuple_size_v<std::tuple<int,long>> == 2);
  static_assert(std::tuple_size_v<std::ranges::subrange<int*>> == 2);
  static_assert(is_tuple_like<std::pair<int,int>>::value);
  static_assert(!is_tuple_like<int>::value);
  // tuple-like -> tuple compatibility and structured binding
  std::pair<int,int> p{1,2};
  std::tuple<int,int> t = p;               // P2165R4 tuple-like conversion
  int arr[3]{7,8,9};
  std::ranges::subrange sr(arr, arr + 3);
  auto& [first, second] = sr;
  std::array<std::string,2> sa{"a", "b"};
  auto& [x, y] = sa;
  std::printf("t=%d,%d pair_eq=%d sub=%d s=%s%s\n",
    std::get<0>(t), std::get<1>(t), (int)(p == std::make_pair(1,2)),
    (int)(second - first), x.c_str(), y.c_str());
}
