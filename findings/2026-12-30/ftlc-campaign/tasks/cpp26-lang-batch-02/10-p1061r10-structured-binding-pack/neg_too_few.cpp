struct S { int a; };
template<class T> int f(T t) { auto [x, y, ...rest] = t; return x + y; }
int main() { return f(S{1}); }
