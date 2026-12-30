// N3658 std::integer_sequence (C++14): compile-time integer sequence, make_index_sequence,
// index_sequence_for, and pack expansion through it.
#include <cstdio>
#include <type_traits>
#include <utility>

template <class T, T... V>
constexpr T sum_seq(std::integer_sequence<T, V...>) {
  T acc = 0;
  T vals[] = {V..., 0};
  for (unsigned i = 0; i < sizeof...(V); ++i) acc += vals[i];
  return acc;
}

template <class T, T... V>
void print_seq(std::integer_sequence<T, V...>) {
  int first = 1;
  int vals[] = {(int)V..., 0};
  for (unsigned i = 0; i < sizeof...(V); ++i) {
    std::printf("%s%d", first ? "" : ",", vals[i]);
    first = 0;
  }
  std::printf("\n");
}

template <class... Ts>
constexpr unsigned long count_args() {
  return std::index_sequence_for<Ts...>::size();
}

int main() {
  static_assert(std::is_same<std::make_integer_sequence<int, 3>,
                             std::integer_sequence<int, 0, 1, 2>>::value, "make_integer_sequence");
  static_assert(std::is_same<std::index_sequence<0, 1, 2>,
                             std::integer_sequence<std::size_t, 0, 1, 2>>::value, "index_sequence");
  static_assert(std::is_same<std::make_index_sequence<4>, std::index_sequence<0, 1, 2, 3>>::value, "make_index_sequence");
  static_assert(std::is_same<std::index_sequence_for<int, char, double>, std::index_sequence<0, 1, 2>>::value, "for");
  static_assert(std::make_index_sequence<0>().size() == 0, "empty");
  static_assert(std::make_integer_sequence<int, 0>::size() == 0, "empty int");
  static_assert(sum_seq(std::make_integer_sequence<int, 5>{}) == 10, "sum 0..4");
  static_assert(std::make_integer_sequence<unsigned, 6>().size() == 6, "size");

  std::printf("sum=%d\n", (int)sum_seq(std::make_integer_sequence<int, 6>{}));
  std::printf("seq="); print_seq(std::make_integer_sequence<int, 5>{});
  std::printf("args=%lu\n", count_args<int, char, double>());
  std::printf("size=%lu\n", std::index_sequence_for<int, char, double>().size());
  return 0;
}
