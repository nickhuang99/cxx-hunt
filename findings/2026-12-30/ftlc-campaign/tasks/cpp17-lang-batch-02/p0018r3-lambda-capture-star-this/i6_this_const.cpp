#include <cstdio>
struct X { int v=1; auto f() const { return [*this]{ return v; }; } };
int main(){ X x; auto l = x.f(); std::printf("%d\n", l()); return 0; }
