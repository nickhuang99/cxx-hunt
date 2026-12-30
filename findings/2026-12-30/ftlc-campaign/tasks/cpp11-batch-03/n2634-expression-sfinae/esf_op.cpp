#include <cstdio>
template<class T> auto f(T a, T b, int) -> decltype(a+b) { return a+b; }
template<class T> int f(T, T, long) { return -1; }
struct X{};
int main(){ printf("%d %d\n", f(1,2,0), f(X{}, X{}, 0)); return 0; }
