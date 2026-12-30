#include <string_view>
#include <cstdio>
int main(){ std::string_view e, v = "a";
  printf("%d %d %d\n", (int)v.ends_with(e), (int)v.ends_with("ba"), (int)e.ends_with(e)); }
