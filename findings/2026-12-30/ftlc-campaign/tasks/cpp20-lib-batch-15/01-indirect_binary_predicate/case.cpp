#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
#include <cstddef>
#include <vector>
#include <list>
#include <forward_list>
#include <string>
#include <algorithm>
#include <ranges>
#include <utility>
// indirect_binary_predicate<F,I1,I2>: F callable on all 4 combinations of
// (indirect-value-t, iter_reference_t) pairs of I1 and I2, result boolean-testable.
struct VoidPred { void operator()(int&, int&) const {} };
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
// callable only on the SAME category (both lvalue refs or both prvalues), NOT on the mixed
// (int&,int) / (int,int&) — which [iterator.concept.indirectbinarypred] requires for ByVal
// (indirect-value-t<ByVal> = iter_value_t<ByVal>& = int&, iter_reference_t<ByVal> = int)
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
template<class F,class A,class B> constexpr bool ibp = std::indirect_binary_predicate<F,A,B>;
int main(){
  std::printf("less_ptr=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)ibp<std::ranges::less, int*, int*>,
    (int)ibp<VoidPred, int*, int*>,
    (int)ibp<Pure, int*, int*>,
    (int)ibp<Pure, ByVal, ByVal>);
  static_assert(std::indirect_binary_predicate<std::ranges::less, int*, int*>);
  static_assert(!std::indirect_binary_predicate<VoidPred, int*, int*>);
  return 0;
}
