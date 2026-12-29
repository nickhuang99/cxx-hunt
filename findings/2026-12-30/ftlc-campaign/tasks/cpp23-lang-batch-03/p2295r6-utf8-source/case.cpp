// P2295R6 UTF-8 source file encoding (BOM + UTF-8 identifiers/literals)
#include <cstdio>
int main(){
  const char* s = "中文";
  /* UTF-8 identifier: */
  int été = 2;
  std::printf("%d\n", été);
  std::printf("%s\n", s);
}
