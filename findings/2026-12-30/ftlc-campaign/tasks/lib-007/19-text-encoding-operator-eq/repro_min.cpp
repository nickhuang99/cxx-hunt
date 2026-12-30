// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <text_encoding>
#include <cstdio>
int main(){ auto a = std::text_encoding::literal(); auto b = std::text_encoding::literal();
  printf("%d\n", (int)(a == b)); }
