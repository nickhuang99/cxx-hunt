// is-integer-like / is-signed-integer-like are exposition-only (<=> __is_integer_like,
// __is_signed_integer_like); observable through weakly_incrementable's requirement on
// iter_difference_t<_Iter> (<iterator> [iterator.concept.winc]).
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
template<class D> struct IncT {
  using difference_type = D;
  IncT& operator++(); IncT operator++(int);
};
template<class D> constexpr bool WI = std::weakly_incrementable<IncT<D>>;
int main(){
  std::printf("signed_int=%d unsigned=%d bool=%d long_long=%d short=%d ptrdiff=%d float=%d\n",
    (int)WI<int>, (int)WI<unsigned>, (int)WI<bool>, (int)WI<long long>,
    (int)WI<short>, (int)WI<std::ptrdiff_t>, (int)WI<float>);
  static_assert(WI<int>);
  static_assert(!WI<unsigned>);   // unsigned is integral but not *signed*_integer_like
  static_assert(!WI<bool>);       // bool is explicitly excluded (__integral_nonbool)
  static_assert(!WI<float>);
  return 0;
}
