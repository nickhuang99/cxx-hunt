#include <cstdio>
namespace A { inline namespace v1 { int x=1; } }
namespace A { inline namespace v1 { int y=2; } }
int main(){ printf("%d %d\n", A::x, A::y); return 0; }
