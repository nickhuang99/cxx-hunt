// 只用特化成员定义，签名用 decltype(+lambda)
template<class T> struct A { void foo(const T); };
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})){}
int main(){}
