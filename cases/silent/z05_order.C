// 对照：把通用定义放在特化之前
template<class T> struct A { void foo(const T); };
template<class T> void A<T>::foo(const T){}
template<> void A<decltype(+[]{})>::foo(const decltype(+[]{})){}
int main(){ return 0; }
