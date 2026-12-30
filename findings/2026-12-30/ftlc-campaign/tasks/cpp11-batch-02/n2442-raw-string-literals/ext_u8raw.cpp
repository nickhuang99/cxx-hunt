#include <cstdio>
int main(){ const char* p = u8R"(hi)"; printf("%d %zu\n", (int)p[0], sizeof(u8R"(hi)")); return 0; }
