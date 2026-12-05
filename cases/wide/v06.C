template<class T> struct A { void foo(const T) &; };
template<> void A<decltype(+[]{}) >::foo(const decltype(+[]{})) &{}
template<class T> void A<T>::foo(const T) &{}
int main(){}
