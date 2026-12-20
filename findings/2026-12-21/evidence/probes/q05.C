// deduction guide for lambda-typed alias
#include <utility>
template<class F> struct H { F f; H(F g): f(g) {} };
H h = H{[](int x){ return x; }};
int main(){ return h.f(2); }
