// probe: member typedefs required on the typed primary std::not_equal_to<int> in C++14
// (cppreference: result_type, first_argument_type, second_argument_type —
//  deprecated in C++17, removed in C++20; present in C++14 [function.objects])
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_fat : std::false_type {};
template <class T> struct has_fat<T, typename voider<typename T::first_argument_type>::type> : std::true_type {};
template <class T, class = void> struct has_sat : std::false_type {};
template <class T> struct has_sat<T, typename voider<typename T::second_argument_type>::type> : std::true_type {};
template <class T, class = void> struct has_rt : std::false_type {};
template <class T> struct has_rt<T, typename voider<typename T::result_type>::type> : std::true_type {};

int main() {
  std::printf("first_argument_type=%d second_argument_type=%d result_type=%d\n",
              (int)has_fat<std::not_equal_to<int> >::value, (int)has_sat<std::not_equal_to<int> >::value,
              (int)has_rt<std::not_equal_to<int> >::value);
  return 0;
}
