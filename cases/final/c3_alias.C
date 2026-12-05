template<class T> struct A { void foo(const T){} };
using L = decltype(+[]{});
template<> void A<L>::foo(const L) {}
int main(){}
