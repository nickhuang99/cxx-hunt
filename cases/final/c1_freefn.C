template<class T> void foo(const T){}
template<> void foo<decltype(+[]{})>(const decltype(+[]{})) {}
int main(){}
