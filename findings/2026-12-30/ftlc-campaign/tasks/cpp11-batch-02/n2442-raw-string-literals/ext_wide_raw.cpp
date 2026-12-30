#include <cstdio>
int main(){ const wchar_t* p = LR"(hi\n)"; printf("%d %d\n", (int)sizeof(LR"(a)"), (int)p[3]); return 0; }
