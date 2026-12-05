template<class T> struct A { void foo(const T) const; };
template<> void A<decltype(+[]{}) >::foo(const decltype(+[]{})) const {}
template<class T> void A<T>::foo(const T) const {}
int main(){}
