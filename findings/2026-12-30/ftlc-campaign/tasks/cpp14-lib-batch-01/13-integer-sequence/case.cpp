// N3658 — std::integer_sequence (C++14): compile-time integer sequence, make_index_sequence,
// index_sequence_for, make_integer_sequence and pack expansion via it.
#include <cstdio>
#include <tuple>
#include <type_traits>
#include <utility>

template <class T, T... V>
int count_all(std::integer_sequence<T, V...>) {
  int total = 0;
  int vals[] = {(int)V..., 0};
  for (unsigned i = 0; i < sizeof...(V); ++i) total += vals[i];
  return total;
}

template <class T, T... V>
constexpr T sum_pack(std::integer_sequence<T, V...>) {
  T acc = 0;
  T vals[] = {V..., 0};
  for (unsigned i = 0; i < sizeof...(V); ++i) acc += vals[i];
  return acc;
}

int main() {
  static_assert(std::is_same<std::make_integer_sequence<int, 3>, std::integer_sequence<int, 0, 1, 2>>::value,
                "make_integer_sequence");
  static_assert(std::is_same<std::index_sequence<0, 1, 2>, std::integer_sequence<unsigned long, 0, 1, 2>>::value,
                "index_sequence == integer_sequence<size_t,...>");
  static_assert(std::is_same<std::index_sequence_for<int, char, double>, std::index_sequence<0, 1, 2>>::value,
                "index_sequence_for");
  static_assert(std::make_index_sequence<0>().size() == 0, "empty index_sequence");
  static_assert(std::make_index_sequence<5>().size() == 5, "size()");

  static_assert(std::is_same<std::make_integer_sequence<int, 0>, std::integer_sequence<int>>::value,
                "N == 0 gives integer_sequence<T>");
  static_assert(std::integer_sequence<unsigned, 9, 8>().size() == 2, "custom type");
  static_assert(std::integer_sequence<char>().size() == 0, "empty pack");
  static_assert(!std::is_same<std::integer_sequence<int>, std::index_sequence<>>::value, "element type differs");
  static_assert(std::is_same<std::integer_sequence<int>::value_type, int>::value, "value_type");

  static_assert(sum_pack(std::integer_sequence<int, 4, 5, 6>{}) == 15, "pack expansion in constexpr");

  // typical use: unpack a tuple through an index_sequence (C++14-style, no C++17 fold)
  int total = count_all(std::integer_sequence<int, 10, 20, 12>{});
  std::printf("total=%d size=%zu\n", total, std::make_index_sequence<3>().size());
  return 0;
}
