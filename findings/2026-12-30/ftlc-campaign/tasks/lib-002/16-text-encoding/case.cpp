#include <text_encoding>
#include <cstdio>
int main(){ auto e = std::text_encoding::literal();
  printf("%d %s\n", (int)e.mib(), e.name()); }
