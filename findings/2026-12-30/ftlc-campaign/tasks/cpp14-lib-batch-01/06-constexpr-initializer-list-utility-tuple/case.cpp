// N3471 — constexpr for <initializer_list>, <utility> and <tuple> (C++14):
// initializer_list begin/end/size, pair/tuple get, make_pair/make_tuple, comparisons and
// converting constructors are usable in constant expressions.
#include <initializer_list>
#include <tuple>
#include <type_traits>
#include <utility>
#include <cstdio>

constexpr std::initializer_list<int> il = {1, 2, 3};
static_assert(il.size() == 3, "initializer_list::size() constexpr");
static_assert(*il.begin() == 1 && *(il.end() - 1) == 3, "initializer_list begin/end constexpr");
static_assert(il.end() - il.begin() == 3, "initializer_list iterator difference constexpr");

constexpr std::pair<int, int> p(1, 2);
constexpr std::pair<int, int> p2 = std::make_pair(7, 8);
static_assert(std::get<0>(p) == 1 && std::get<1>(p2) == 8, "constexpr pair get + make_pair");
static_assert(p < p2, "constexpr pair comparison");
static_assert(p == std::pair<int, int>(1, 2), "constexpr pair equality");
static_assert(std::get<0>(std::pair<int, int>(4, 5)) == 4, "constexpr get on temporary pair");

constexpr std::pair<int, long> conv_p(std::pair<short, long>(3, 9L));  // converting ctor constexpr
static_assert(conv_p.first == 3 && conv_p.second == 9, "constexpr converting pair ctor");

constexpr std::tuple<int, double, char> t(1, 2.5, 'z');
static_assert(std::get<0>(t) == 1 && std::get<1>(t) == 2.5 && std::get<2>(t) == 'z', "constexpr tuple get");
static_assert(std::tuple_size<std::tuple<int, double, char>>::value == 3, "tuple_size");
static_assert(std::is_same<std::tuple_element<1, std::tuple<int, double, char>>::type, double>::value,
              "tuple_element");

constexpr std::tuple<int, int> mt = std::make_tuple(4, 5);
static_assert(std::get<1>(mt) == 5, "constexpr make_tuple");

// nested get + tuple comparisons (constexpr in C++14, N3471)
constexpr std::pair<int, int> got = std::get<1>(std::make_pair(std::make_pair(1, 2), std::make_pair(3, 4)));
static_assert(got.second == 4, "constexpr nested get");
constexpr bool tuple_lt = std::make_tuple(1, 2) < std::make_tuple(1, 3);
static_assert(tuple_lt, "constexpr tuple operator<");
static_assert(std::make_tuple(1, 2) == std::make_tuple(1, 2), "constexpr tuple operator==");
static_assert(std::tuple<int, int>(5, 6) != std::tuple<int, int>(5, 7), "constexpr tuple operator!=");

// pair converting constructor and pair/tuple copies in constexpr contexts
constexpr int pair_sum() {
  std::pair<int, int> q(1, 2);
  std::pair<int, int> r(q);
  return r.first + r.second;
}
static_assert(pair_sum() == 3, "constexpr copy of pair");

int main() {
  std::printf("%zu %d %d %.1f %c %d %d %ld\n", il.size(), p.first, p2.second, std::get<1>(t), std::get<2>(t),
              (int)tuple_lt, pair_sum(), conv_p.second);
  return 0;
}
