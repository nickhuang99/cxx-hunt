// indirectly_readable_traits: ptr, const-qualified, array, value_type, element_type, conflict -> empty
#include <iterator>
#include <type_traits>
#include <cstdio>
struct WithValue { using value_type = int; };
struct WithElem { using element_type = long; };
struct WithBoth { using value_type = int; using element_type = long; };
template<class T, class=void> struct has_vt : std::false_type {};
template<class T> struct has_vt<T, std::void_t<typename std::indirectly_readable_traits<T>::value_type>> : std::true_type {};
int main(){
  std::printf("ptr=%d cptr=%d arr=%d arr_const=%d withval=%d withelem=%d both_has=%d const_withval=%d\n",
    (int)std::is_same_v<std::indirectly_readable_traits<int*>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<int* const>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<int[3]>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<const int[3]>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<WithValue>::value_type, int>,
    (int)std::is_same_v<std::indirectly_readable_traits<WithElem>::value_type, long>,
    (int)has_vt<WithBoth>::value,
    (int)std::is_same_v<std::indirectly_readable_traits<const WithValue>::value_type, int>);
  static_assert(std::is_same_v<std::indirectly_readable_traits<int*>::value_type, int>);
  return 0;
}
