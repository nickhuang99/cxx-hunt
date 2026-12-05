template<class T> struct A { void foo(const T); };
template<> struct A<decltype(+[]{}) > { void foo(const decltype(+[]{})); };
void A<decltype(+[]{}) >::foo(const decltype(+[]{})){}
int main(){}
