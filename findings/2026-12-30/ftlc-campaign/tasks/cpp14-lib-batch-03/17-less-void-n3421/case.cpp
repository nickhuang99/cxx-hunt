// N3421 std::less (C++14): typed + transparent specialization (cppreference less example)
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_it : std::false_type {};
template <class T> struct has_it<T, typename voider<typename T::is_transparent>::type> : std::true_type {};

template <typename A, typename B, typename C = std::less<>>
constexpr bool fun(A a, B b, C cmp = C{}) { return cmp(a, b); }

static_assert(fun(1, 2) == true, "less<> 1<2");
static_assert(fun(1.0, 1) == false, "less<> 1.0<1");
static_assert(fun(1, 2.0) == true, "less<> 1<2.0");
static_assert(std::less<int>{}(5, 5.6) == false, "less<int> 5<5");
static_assert(std::less<double>{}(5, 5.6) == true, "less<double> 5.0<5.6");
static_assert(std::less<>{}(5, 5.6) == true, "less<> 5.0<5.6");

struct P { int v; };
bool operator<(const P& a, const P& b) { return a.v < b.v; }

int main() {
  static_assert(has_it<std::less<> >::value, "less<> transparent");
  static_assert(!has_it<std::less<int> >::value, "less<int> not transparent");
  std::printf("i=%d %d\n", std::less<int>()(3, 4), std::less<int>()(4, 3));
  int arr[3] = {0, 1, 2};
  std::printf("ptr=%d %d\n", std::less<>()(&arr[0], &arr[2]), std::less<>()(&arr[2], &arr[0]));
  std::printf("p=%d %d\n", std::less<>()(P{1}, P{2}), std::less<>()(P{2}, P{1}));
  return 0;
}
