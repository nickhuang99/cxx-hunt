template<class T> void f(T t){}
template<> void f<decltype([]()->void{})>(decltype([]()->void{}) t){}
