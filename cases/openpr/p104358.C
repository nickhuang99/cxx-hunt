// PR104358: signature of template function with template lambda(converting)
template<class T> void f(T, decltype(+[]{})){}
int main(){ return 0; }
