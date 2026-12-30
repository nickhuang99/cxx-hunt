// probe: member typedefs required on the typed primary std::bit_not<int> in C++14
// (cppreference: result_type, argument_type / first_argument_type, second_argument_type —
//  deprecated in C++17, removed in C++20; present in C++14 [function.objects])
#include <cstdio>
#include <functional>
#include <type_traits>

template <class...> struct voider { using type = void; };
template <class T, class = void> struct has_arg : std::false_type {};
template <class T> struct has_arg<T, typename voider<typename T::argument_type>::type> : std::true_type {};
template <class T, class = void> struct has_rt : std::false_type {};
template <class T> struct has_rt<T, typename voider<typename T::result_type>::type> : std::true_type {};

int main() {
  std::printf("argument_type=%d result_type=%d\n",
              (int)has_arg<std::bit_not<int> >::value, (int)has_rt<std::bit_not<int> >::value);
  return 0;
}
