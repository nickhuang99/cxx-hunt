#include <string_view>
#include <cstdio>
int main(){ std::string_view v, e;
  printf("%d %d %d\n", (int)v.starts_with(e), (int)v.starts_with("a"), (int)std::string_view("a").starts_with(v)); }
