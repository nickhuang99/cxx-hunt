#include <spanstream>
#include <cstdio>
int main(){ char a[8]; std::spanbuf s(a);
  s << 42;
  auto sp = s.span();
  printf("%zu\n", sp.size()); }
