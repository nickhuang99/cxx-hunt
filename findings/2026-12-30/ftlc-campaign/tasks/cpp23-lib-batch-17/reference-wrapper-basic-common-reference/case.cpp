// cpp23-lib-batch-17 / basic_common_reference<reference_wrapper> (P2655R3 [refwrap.helpers] utility/functional/reference wrapper/basic common reference)
#include <functional>
#include <type_traits>
#include <cstdio>
template <class T, class U, class = void> struct has_cref : std::false_type {};
template <class T, class U> struct has_cref<T, U, std::void_t<std::common_reference_t<T, U>>> : std::true_type {};
int main() {
  int i = 0;
  long l = 0;
  // [meta.trans.other]: C(R, T) = common_reference_t<R::type&, TQ> when R is the only reference_wrapper
  static_assert(std::is_same_v<std::common_reference_t<std::reference_wrapper<int>&, int&>, int&>);
  static_assert(std::is_same_v<std::common_reference_t<int&, std::reference_wrapper<int>&>, int&>);
  static_assert(std::is_same_v<std::common_reference_t<std::reference_wrapper<int>&, long&>, long>);
  static_assert(std::is_same_v<std::common_reference_t<std::reference_wrapper<int>&, std::reference_wrapper<long>&>, long>);
  static_assert(std::is_same_v<std::common_reference_t<const std::reference_wrapper<int>&, const int&>, const int&>);
  static_assert(std::is_same_v<std::common_reference_t<std::reference_wrapper<int>&, std::reference_wrapper<int>&>, std::reference_wrapper<int>&>);
  static_assert(std::common_reference_with<std::reference_wrapper<int>&, int&>);
  auto rw = std::ref(i);
  static_assert(std::common_reference_with<int&, decltype(rw)>);
  int& r = rw;   // implicit conversion through the common reference type int&
  r = 41;
  std::printf("i=%d l=%ld conv=%d cref_wl=%d\n", i, l,
    (int)std::is_convertible_v<std::reference_wrapper<int>&, std::common_reference_t<std::reference_wrapper<int>&, long&>>,
    (int)has_cref<std::reference_wrapper<int>&, std::reference_wrapper<int>&>::value);
}
