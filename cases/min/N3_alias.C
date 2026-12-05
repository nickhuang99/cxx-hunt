using L = decltype(+[]{});
template<class T> struct A { void foo(const T){} };
template<> void A<L>::foo(const L){}
int main(){}
