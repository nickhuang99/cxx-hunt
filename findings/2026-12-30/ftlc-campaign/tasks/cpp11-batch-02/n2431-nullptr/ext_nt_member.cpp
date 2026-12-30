#include <cstdio>
struct S{int m;};
int main(){ int S::* p = nullptr; printf("%d\n", (int)(p == nullptr)); return 0; }
