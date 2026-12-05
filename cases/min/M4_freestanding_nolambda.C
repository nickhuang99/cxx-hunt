template<class T> void f(const T){}
template<> void f<void(*)()>(const void(*)()){}
int main(){}
