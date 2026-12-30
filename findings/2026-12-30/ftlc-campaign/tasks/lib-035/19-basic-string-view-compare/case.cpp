#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.compare("abcdef"), (int)(v.compare(1, 3, "bcd") == 0), (int)(v.compare("ab") > 0)); }
