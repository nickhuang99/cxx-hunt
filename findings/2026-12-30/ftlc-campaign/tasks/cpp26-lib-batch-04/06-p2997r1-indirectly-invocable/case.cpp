// P2997R1 (DR20) Removing the common reference requirement from the indirectly invocable concepts (C++26)
// indirectly_unary_invocable / indirectly_regular_unary_invocable no longer require F& to be
// invocable with iter_common_reference_t<I>; they use indirect-value-t<I> and iter_reference_t<I>.
#include <concepts>
#include <iterator>
#include <cstdio>
struct T { int v; };
struct Pr { operator T() const { return T{7}; } };
struct It {
  using value_type = T; using difference_type = long;
  using iterator_concept = std::input_iterator_tag;
  Pr operator*() const { return Pr{}; }
  It& operator++() { return *this; } void operator++(int) {}
  bool operator==(const It&) const { return true; }
};
struct X { int x; }; struct Y { double y; };
struct F { X operator()(T&) const { return X{1}; } Y operator()(Pr) const { return Y{2}; } };
struct G { int operator()(T&) const { return 1; } int operator()(Pr) const { return 2; } };
int main() {
  std::printf("readable=%d inv_val=%d inv_ref=%d common_ref=%d unary_F=%d unary_G=%d\n",
              (int)std::indirectly_readable<It>,
              (int)std::invocable<F&, std::iter_value_t<It>&>,
              (int)std::invocable<F&, std::iter_reference_t<It>>,
              (int)std::common_reference_with<X, Y>,
              (int)std::indirectly_unary_invocable<F, It>,
              (int)std::indirectly_unary_invocable<G, It>);
}
