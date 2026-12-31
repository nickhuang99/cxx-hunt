#include <cstdio>
struct B { virtual int f() const { return 1; } };
struct D final : B { int f() const final { return 2; } };
int main(){ D d; B& b = d; std::printf("%d\n", b.f()); return 0; }
