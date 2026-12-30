#include <string_view>
#include <cstdio>
int main(){ const char arr[] = "hi";
  std::basic_string_view sv{arr};
  std::string_view sv2 = sv;
  printf("%zu %s\n", sv2.size(), sv2.data()); }
