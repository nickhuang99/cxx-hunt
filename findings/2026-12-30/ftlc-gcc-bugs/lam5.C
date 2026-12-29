template<class T> void f(T t){}
template<> void f<decltype([]{return 0;})>(int t){}
int main(){}
