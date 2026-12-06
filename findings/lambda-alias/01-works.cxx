#include <cstdio>
using L = decltype([](int x){ return x * 2; });
struct S { using M = decltype([](int y){ return y + 1; }); };
template<class T> void f(T)            { printf("primary\n"); }
template<>        void f<L>(L)         { printf("specialized on L\n"); }
template<>        void f<S::M>(S::M)   { printf("specialized on S::M\n"); }
int main() { f(L{}); f(S::M{}); f(42); }
