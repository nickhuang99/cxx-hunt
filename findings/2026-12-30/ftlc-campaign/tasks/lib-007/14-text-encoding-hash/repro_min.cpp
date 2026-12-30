// minimal repro (same code as case.cpp; see result.txt for the three-way matrix)
#include <text_encoding>
#include <cstdio>
int main(){ std::hash<std::text_encoding> h;
  auto e = std::text_encoding::literal();
  printf("%d\n", (int)(h(e) == h(e))); }
