#include <sstream>
#include <string_view>
#include <cstdio>
int main(){
  std::istringstream is("abc");
  std::string_view v = is.view();
  std::printf("%zu %c\n", v.size(), v[0]);
  return 0;
}
