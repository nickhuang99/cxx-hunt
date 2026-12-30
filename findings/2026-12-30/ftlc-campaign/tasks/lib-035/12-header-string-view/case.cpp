#include <string_view>
#include <cstdio>
int main(){ std::string_view v("xyz", 2);
  printf("%zu %c\n", v.size(), v[1]); }
