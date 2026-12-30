// P0732R2 counter-example: a class type used as a non-type template parameter
// must be a structural type with strong structural equality ([temp.param]);
// a class without operator== is not a valid NTTP type in C++20.
struct P { int x; };
template <P p> struct S { static constexpr int v = p.x; };
int main() { return S<P{1}>::v; }
