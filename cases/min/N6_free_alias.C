using L = decltype(+[]{});
template<class T> void f(const T){}
template<> void f<L>(const L){}
int main(){}
