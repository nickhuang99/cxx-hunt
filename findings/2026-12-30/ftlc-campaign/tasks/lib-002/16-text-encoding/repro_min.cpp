// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <text_encoding>
#include <cstdio>
int main(){ auto e = std::text_encoding::literal();
  printf("%d %s\n", (int)e.mib(), e.name()); }
