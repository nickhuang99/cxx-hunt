#include <text_encoding>
#include <cstdio>
int main(){ std::hash<std::text_encoding> h;
  auto e = std::text_encoding::literal();
  printf("%d\n", (int)(h(e) == h(e))); }
