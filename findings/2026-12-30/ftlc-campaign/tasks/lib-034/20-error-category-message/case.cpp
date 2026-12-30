#include <system_error>
#include <cstdio>
int main(){
  std::string m = std::generic_category().message(2);
  printf("%zu %d\n", m.size(), (int)(m.size() > 0));
  printf("%s\n", std::generic_category().name()); }
