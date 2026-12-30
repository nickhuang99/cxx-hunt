// utility/tuple/ignore — std::ignore placeholder in tie assignment (C++11 [tuple.creation])
#include <tuple>
#include <cstdio>
#include <string>
int main(){
  int a=0; std::string s;
  std::tie(a, std::ignore, s) = std::make_tuple(3, 4.5, std::string("hi"));
  std::printf("a=%d s=%s\n", a, s.c_str());
  std::tie(std::ignore, std::ignore) = std::make_tuple(1,2);
  std::ignore = 5;
  std::printf("ignore-ok=1\n");
  return 0;
}
