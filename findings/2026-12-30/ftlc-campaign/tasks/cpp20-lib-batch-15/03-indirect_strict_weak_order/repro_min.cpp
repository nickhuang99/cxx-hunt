#include <iterator>
#include <concepts>
#include <type_traits>
#include <cstdio>
// *i returns a prvalue int: iter_value_t<It> = int, iter_reference_t<It> = int
struct ByVal {
  using value_type = int; using difference_type = std::ptrdiff_t;
  int operator*() const { return 1; }
  ByVal& operator++() { return *this; }
  ByVal operator++(int) { return *this; }
};
// callable on (int&,int&) and (int,int) only — NOT on the mixed (int&,int)/(int,int&)
struct Pure {
  template<class A, class B> requires (std::is_lvalue_reference_v<A> == std::is_lvalue_reference_v<B>)
  bool operator()(A&&, B&&) const { return true; }
};
int main(){
  std::printf("ibp=%d ier=%d isw=%d\n",
    (int)std::indirect_binary_predicate<Pure, ByVal, ByVal>,
    (int)std::indirect_equivalence_relation<Pure, ByVal, ByVal>,
    (int)std::indirect_strict_weak_order<Pure, ByVal, ByVal>);
  return 0;
}
