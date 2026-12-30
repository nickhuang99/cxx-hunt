#include <string_view>
#include <cstdio>
int main(){ std::string_view v = "abcdef";
  printf("%d %d %d\n", (int)v.starts_with("abc"), (int)v.starts_with("def"), (int)v.starts_with('a')); }
