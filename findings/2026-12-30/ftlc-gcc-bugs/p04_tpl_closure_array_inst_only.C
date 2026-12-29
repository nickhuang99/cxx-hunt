template<class T> void f(decltype([]{}) (*s)[4]) {}
template void f<int>(decltype([]{}) (*)[4]);
int main(){}
