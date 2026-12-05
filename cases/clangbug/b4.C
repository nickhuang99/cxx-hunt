template<class T> void f(T t){}
template<> void f<decltype([](){1+1;})>(decltype([](){1+1;}) t){}
