#include <concepts>
#include <iterator>
struct T { int v; };
struct Pr { operator T() const { return T{7}; } };
struct It { using value_type = T; using difference_type = long; using iterator_concept = std::input_iterator_tag;
  Pr operator*() const { return Pr{}; } It& operator++() { return *this; } void operator++(int) {}
  bool operator==(const It&) const { return true; } };
struct X { int x; }; struct Y { double y; };
struct F { X operator()(T&) const { return X{1}; } Y operator()(Pr) const { return Y{2}; } };
static_assert(std::indirectly_unary_invocable<F, It>);
int main() {}
