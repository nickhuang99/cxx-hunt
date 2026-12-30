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
// indirect_strict_weak_order: strict weak ordering over all 4 value/reference combinations.
struct VoidPred { void operator()(int&, int&) const {} };
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
template<class F,class A,class B> constexpr bool isw = std::indirect_strict_weak_order<F,A,B>;
int main(){
  std::printf("less_ptr=%d less_ptr_long=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)isw<std::ranges::less, int*, int*>,
    (int)isw<std::ranges::less, int*, long*>,
    (int)isw<VoidPred, int*, int*>,
    (int)isw<Pure, int*, int*>,
    (int)isw<Pure, ByVal, ByVal>);
  static_assert(std::indirect_strict_weak_order<std::ranges::less, int*, int*>);
  static_assert(!std::indirect_strict_weak_order<VoidPred, int*, int*>);
  return 0;
}
