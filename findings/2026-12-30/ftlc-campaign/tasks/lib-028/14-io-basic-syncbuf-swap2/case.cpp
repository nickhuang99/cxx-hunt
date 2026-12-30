#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b;
  a.swap(b); std::swap(a, b);
  std::printf("swapped ok\n"); }
