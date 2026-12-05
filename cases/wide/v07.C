template<class T> struct A { template<class U> void foo(const U, const T); };
template<> template<class U> void A<decltype(+[]{}) >::foo(const U, const decltype(+[]{})){}
int main(){}
