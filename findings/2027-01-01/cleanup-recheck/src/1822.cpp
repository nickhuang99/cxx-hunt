#include <cstdio>
template<int N> struct A{ int v = N; using D = A; };
struct B : A<1>, A<2> {};
using D = A<1>;
int main() { std::printf("%d\n", B{}.D::v); return 0; }
