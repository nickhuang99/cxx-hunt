using L = decltype([]{});
template<class T> void f(L (*s)[4]) {}
int main(){ f<int>(nullptr); }
