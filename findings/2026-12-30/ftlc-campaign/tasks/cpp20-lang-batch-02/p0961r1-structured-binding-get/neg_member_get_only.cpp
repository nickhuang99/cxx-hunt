// P0961R1 counter-example: class with a non-template member get() in its base,
// a tuple_size specialization, and NON-ACCESSIBLE-like layout... here: no ADL
// get<>() at all.  Per P0961R1 the member get() is NOT used (not a template
// with a non-type parameter); with no tuple_size specialization the binding
// falls to case 3 (public data members).  With a tuple_size specialization
// present but no usable get, the program is ill-formed in C++20.
#include <tuple>
struct Base { int get() const { return -1; } };
struct X : Base { };
namespace std {
template <> struct tuple_size<X> : integral_constant<size_t, 1> {};
template <> struct tuple_element<0, X> { using type = int; };
}
int main() { X x; auto [y] = x; return y; }
