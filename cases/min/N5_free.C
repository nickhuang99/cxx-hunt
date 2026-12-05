template<class T> void f(const T){}
template<> void f<decltype(+[]{})>(const decltype(+[]{})){}
int main(){}
