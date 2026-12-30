#include <cstdio>
namespace A { inline namespace v1 { struct S{int v;}; } }
namespace A { namespace v2 { struct S{int w;}; } }
int main(){ A::v2::S s{5}; printf("%d\n", s.w); return 0; }
