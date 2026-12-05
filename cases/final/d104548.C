template<class T> struct A { using U = T; };
template<class T> struct B { using U = typename A<decltype(+[]{})>::U; };
int main(){ B<int> b; return 0; }
