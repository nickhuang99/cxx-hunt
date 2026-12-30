#include <cstdio>
int main(){ const char* p = u8"hi"; printf("%zu %d\n", sizeof(u8"hi"), (int)p[0]); return 0; }
