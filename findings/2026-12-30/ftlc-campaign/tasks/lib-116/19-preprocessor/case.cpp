#include <cstdio>
#define CAT(a,b) a##b
#define STR(x) #x
int main(){ int ab = 3;
  std::printf("%d %s %ld\n", CAT(a,b), STR(x), (long)(2*3)); }
