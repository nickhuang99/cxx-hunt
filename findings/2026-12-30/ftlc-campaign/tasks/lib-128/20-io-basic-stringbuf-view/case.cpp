#include <sstream>
#include <string_view>
#include <cstdio>
int main(){
  std::stringbuf sb("hello");
  std::string_view v = sb.view();
  std::printf("%zu %c\n", v.size(), v[0]);
  return 0;
}
