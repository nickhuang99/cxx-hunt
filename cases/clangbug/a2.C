template<class T> void f(T t){}
template<> void f<decltype([]{return 1;})>(decltype([]{return 1;}) t){}
