#include <string>
#include <cstdio>
int main(){ std::string a = "abcdef";
  int c1 = a.compare(1, 3, "bcd"), c2 = a.compare("abc"), c3 = a.compare(0, 2, "cd");
  printf("%d %d %d\n", (int)(c1==0), (int)(c2>0), (int)(c3<0)); }
