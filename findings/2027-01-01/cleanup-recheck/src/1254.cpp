#include <cstdio>
struct P { int& a; int& b; };
P make(int& x, int& y) { return P{x, y}; }
int main(){ int x=1,y=2; auto& r = make(x,y); std::printf("%d\n", r.a); }
