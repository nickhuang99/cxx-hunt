// incrementable_traits: pointers -> ptrdiff_t, ::difference_type, operator- (integral), const T, empty primary
#include <iterator>
#include <type_traits>
#include <cstddef>
#include <cstdio>
struct WithDiff { using difference_type = int; };
struct WithSub { friend long operator-(const WithSub&, const WithSub&); };
struct WithSubDbl { friend double operator-(const WithSubDbl&, const WithSubDbl&); };
struct Empty {};
template<class T, class=void> struct has_dt : std::false_type {};
template<class T> struct has_dt<T, std::void_t<typename std::incrementable_traits<T>::difference_type>> : std::true_type {};
int main(){
  std::printf("ptr=%d cptr=%d withdiff=%d withsub=%d nonsub=%d empty_has=%d const_withdiff=%d\n",
    (int)std::is_same_v<std::incrementable_traits<int*>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<const int*>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<WithDiff>::difference_type, int>,
    (int)std::is_same_v<std::incrementable_traits<WithSub>::difference_type, long>,
    (int)has_dt<WithSubDbl>::value,
    (int)has_dt<Empty>::value,
    (int)std::is_same_v<std::incrementable_traits<const WithDiff>::difference_type, int>);
  static_assert(std::is_same_v<std::incrementable_traits<int*>::difference_type, std::ptrdiff_t>);
  static_assert(std::is_same_v<std::incrementable_traits<WithDiff>::difference_type, int>);
  return 0;
}
