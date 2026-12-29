template<class T> void f(decltype([]{}) (*s)[4]) {}
int main(){ f<int>(nullptr); }
