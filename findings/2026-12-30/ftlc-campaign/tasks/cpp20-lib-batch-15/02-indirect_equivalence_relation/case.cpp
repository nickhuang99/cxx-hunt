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
// indirect_equivalence_relation: equivalence relation F over all 4 value/reference combinations.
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
template<class F,class A,class B> constexpr bool ier = std::indirect_equivalence_relation<F,A,B>;
int main(){
  std::printf("eq_ptr=%d vpred=%d pure_int=%d pure_byval=%d\n",
    (int)ier<std::ranges::equal_to, int*, int*>,
    (int)ier<VoidPred, int*, int*>,
    (int)ier<Pure, int*, int*>,
    (int)ier<Pure, ByVal, ByVal>);
  static_assert(std::indirect_equivalence_relation<std::ranges::equal_to, int*, int*>);
  static_assert(!std::indirect_equivalence_relation<VoidPred, int*, int*>);
  return 0;
}
