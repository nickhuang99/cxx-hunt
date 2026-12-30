#include <system_error>
#include <cstdio>
int main(){
  const std::error_category& g = std::generic_category();
  const std::error_category& s = std::system_category();
  printf("%d %d %d\n", (int)(g == g), (int)(g == s), (int)(g != s)); }
