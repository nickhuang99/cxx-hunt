template<class T> void f(T t){}
void g(){ f<decltype([]()->int{return 0;})>(nullptr); }
