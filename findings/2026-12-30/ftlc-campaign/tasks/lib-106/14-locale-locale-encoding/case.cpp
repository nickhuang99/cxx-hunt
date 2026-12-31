#include <locale>
#include <cstdio>
int main(){ std::locale l; auto e = l.encoding();
  printf("[%s]\n", e.name()); }
