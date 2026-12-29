// N4266: Attributes for namespaces and enumerators (C++17)
// [namespace.def] named-namespace-definition: 'namespace attribute-specifier-seq ident'
// [dcl.enum] enumerator-definition: 'identifier attribute-specifier-seq'
// [dcl.attr.deprecated]: can be applied to a namespace and to an enumerator
#include <cstdio>
enum E { e0 [[deprecated]] = 0, e1 [[deprecated("old one")]] = 1, e2 = 2 };
namespace [[deprecated("use M")]] N { int f(){ return 5; } }
namespace [[deprecated]] M { int g(){ return 6; } }
int main(){ std::printf("%d %d %d\n", N::f(), M::g(), (int)e2); return 0; }
