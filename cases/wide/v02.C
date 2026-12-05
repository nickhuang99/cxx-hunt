template<class T> struct A { void foo(T); };
template<> void A<decltype([]{}) >::foo(decltype([]{})){}
template<class T> void A<T>::foo(T){}
int main(){}
