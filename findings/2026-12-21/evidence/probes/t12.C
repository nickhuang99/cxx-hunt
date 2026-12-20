template<class T> void f(T){}
template<> void f<int>(int){}
template<> void f<int>(int){}
int main(){}
