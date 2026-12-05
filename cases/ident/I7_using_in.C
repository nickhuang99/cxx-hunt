template<class T> struct A { using LT = decltype(+[]{}); void foo(const LT){} };
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})){}
int main(){}
