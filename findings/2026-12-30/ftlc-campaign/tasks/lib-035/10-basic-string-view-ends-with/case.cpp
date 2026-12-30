#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.ends_with("def"), (int)v.ends_with("abc"), (int)v.ends_with('f')); }
