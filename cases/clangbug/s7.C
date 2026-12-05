template<class T> void f(T t){}
template<> void f<decltype([]()->int{})>(decltype([]()->int{}) t){}
