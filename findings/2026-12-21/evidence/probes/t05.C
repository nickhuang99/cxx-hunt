template<class T = decltype([]{ static int x; return x; }())> struct S {};
int main(){}
