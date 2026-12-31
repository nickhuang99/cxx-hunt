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
  std::printf("ibp=%d ier=%d isw=%d\n",
    (int)std::indirect_binary_predicate<Pure, ByVal, ByVal>,
    (int)std::indirect_equivalence_relation<Pure, ByVal, ByVal>,
    (int)std::indirect_strict_weak_order<Pure, ByVal, ByVal>);
}
