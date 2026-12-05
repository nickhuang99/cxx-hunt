template<class T> void g(T t){}
template<> void g<decltype([]{return 0;})>(decltype([]{return 0;}) t);
void h(){ g<decltype([]{return 0;})>(nullptr); }
