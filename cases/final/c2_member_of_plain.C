struct A { template<class T> void foo(const T){} };
template<> void A::foo<decltype(+[]{})>(const decltype(+[]{})) {}
int main(){}
