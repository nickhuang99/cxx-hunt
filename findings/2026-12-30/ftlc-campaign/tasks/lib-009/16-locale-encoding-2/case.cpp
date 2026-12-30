#include <locale>
#include <cstdio>
int main(){ std::locale l("C"); auto e = l.encoding();
  printf("%d %s\n", (int)e.mib(), e.name()); }
