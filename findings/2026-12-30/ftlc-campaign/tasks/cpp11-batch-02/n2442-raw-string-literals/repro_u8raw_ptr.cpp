#include <cstdio>
int main(){ const char* p = u8R"(hi)"; printf("%zu %d\n", sizeof(u8R"(hi)"), (int)p[0]); return 0; }
