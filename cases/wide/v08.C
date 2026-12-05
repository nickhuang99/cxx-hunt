template<class T> struct A { void foo(const T) noexcept; };
template<> void A<decltype(+[]{}) >::foo(const decltype(+[]{})) noexcept{}
template<class T> void A<T>::foo(const T) noexcept{}
int main(){}
