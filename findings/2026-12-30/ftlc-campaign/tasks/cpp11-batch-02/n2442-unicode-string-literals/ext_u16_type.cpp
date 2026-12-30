#include <cstdio>
#include <cstddef>
int main(){ printf("%d %d\n", (int)sizeof(u"A"[0]), (int)sizeof(U"A"[0])); return 0; }
