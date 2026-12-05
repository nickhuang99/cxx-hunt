// PR102728 变体：requires 表达式里出现 lambda
template<class T> struct A { void foo(const T); };
template<class T> requires (sizeof(T)>0) void g(T){}
template<> void g(decltype(+[]{})){}
int main(){}
