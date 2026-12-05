template<class T> void f(T t){}
template<> void f<decltype([]()->int{return 0;})>(decltype([]()->int{return 0;}) t){}
int main(){}
