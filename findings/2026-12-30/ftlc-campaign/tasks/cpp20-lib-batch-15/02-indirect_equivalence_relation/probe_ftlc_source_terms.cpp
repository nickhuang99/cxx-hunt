// sub-term probe for the DIFF: shows ftlc checks only iter_reference_t<A>,iter_reference_t<B>
// (int,int) and misses indirect-value-t<I> = iter_value_t<I>& combinations.
#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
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
int main(){
  std::printf("pred_rr=%d pred_vv=%d pred_rv=%d pred_vr=%d\n",
    (int)std::predicate<Pure&, int&, int&>, (int)std::predicate<Pure&, int, int>,
    (int)std::predicate<Pure&, int&, int>, (int)std::predicate<Pure&, int, int&>);
  std::printf("val=%d ref=%d\n",
    (int)std::is_same_v<std::iter_value_t<ByVal>, int>,
    (int)std::is_same_v<std::iter_reference_t<ByVal>, int>);
  return 0;
}
