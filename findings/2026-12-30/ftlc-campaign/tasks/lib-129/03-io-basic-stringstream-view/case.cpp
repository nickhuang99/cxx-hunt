#include <sstream>
#include <string_view>
#include <cstdio>
int main(){
  std::stringstream ss("ab");
  std::string_view v = ss.view();
  std::printf("%zu %c\n", v.size(), v[0]);
  return 0;
}
