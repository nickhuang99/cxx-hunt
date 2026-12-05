template<class T> struct A { void foo(const T){} };
template<> void A<decltype(+[]{})[3]>::foo(const decltype(+[]{})[3]) {}
int main(){}
