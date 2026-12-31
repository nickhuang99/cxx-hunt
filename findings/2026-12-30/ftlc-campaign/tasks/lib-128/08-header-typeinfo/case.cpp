#include <typeinfo>
#include <type_traits>
#include <cstdio>
struct A { virtual ~A(){} };
struct B : A {};
int main(){ B b; const std::type_info& t = typeid(b); std::printf("%d\n", t == typeid(A) ? 0 : 1); return 0; }
