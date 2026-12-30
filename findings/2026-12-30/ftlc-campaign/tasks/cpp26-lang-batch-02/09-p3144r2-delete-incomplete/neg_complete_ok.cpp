#include <cstdio>
struct S { int x; ~S() { std::printf("dtor\n"); } };
void del(S* p) { delete p; }
int main() { S* p = new S{1}; del(p); return 0; }
