#include <text_encoding>
#include <cstdio>
int main(){ auto a = std::text_encoding::literal(), b = std::text_encoding::literal();
  std::printf("%d\n", (int)(a == b)); }
