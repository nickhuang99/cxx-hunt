template<class T> void f(T){}
void g(){ f<decltype([](){})>({}); }
