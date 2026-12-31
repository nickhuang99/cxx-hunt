#include <text_encoding>
#include <functional>
#include <cstdio>
int main(){ std::text_encoding e = std::text_encoding::literal(); std::hash<std::text_encoding> h;
  std::printf("%d\n", (int)(h(e) == h(e))); }
