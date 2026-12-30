#include <cstdio>
namespace L { inline namespace v1 { struct S{}; void use(S){ printf("v1\n"); } } namespace v2 { void use(S); } }
namespace L { void use_inline(S s){ use(s); } }
int main(){ L::use_inline(L::S{}); L::use(L::S{}); L::v1::use(L::S{}); return 0; }
