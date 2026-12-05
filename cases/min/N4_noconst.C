template<class T> struct A { void foo(T){} };
template<> void A<decltype(+[]{})>::foo(decltype(+[]{})){}
int main(){}
