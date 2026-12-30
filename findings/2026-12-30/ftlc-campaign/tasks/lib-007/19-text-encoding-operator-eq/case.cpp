#include <text_encoding>
#include <cstdio>
int main(){ auto a = std::text_encoding::literal(); auto b = std::text_encoding::literal();
  printf("%d\n", (int)(a == b)); }
