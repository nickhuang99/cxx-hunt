// feature 15 boundary probe (cppreference iterator_traits SFINAE-friendliness is usually written with a requires-expression)
// [expr.prim.req]/4: a requires-expression whose requirements contain invalid types/expressions and that does not
// appear within the declaration of a templated entity is ill-formed (gcc/clang reject; ftlc accepts and evaluates false).
#include <iterator>
struct NotIter {};
constexpr bool has_value_type = requires { typename std::iterator_traits<NotIter>::value_type; };
int main(){ return has_value_type ? 1 : 0; }
