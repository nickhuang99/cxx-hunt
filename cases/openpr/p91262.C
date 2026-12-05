// PR91262: using template type parameter after typename
template<class T> struct A { using U = typename T::type; };
template<class T> void f(typename A<T>::U){}
int main(){}
