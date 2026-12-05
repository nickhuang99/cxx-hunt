template<class T> struct A { auto foo(const T) -> int; };
template<> auto A<decltype(+[]{}) >::foo(const decltype(+[]{})) -> int { return 0; }
template<class T> auto A<T>::foo(const T) -> int { return 0; }
int main(){}
