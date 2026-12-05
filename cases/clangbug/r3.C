template<class T> void f(T t){}
template<> void f<decltype([](){})>(decltype([](){}) t){}
