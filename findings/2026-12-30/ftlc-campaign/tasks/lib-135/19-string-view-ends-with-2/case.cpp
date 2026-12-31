#include <string_view>
#include <cstdio>
int main(){
  std::string_view s = "abc";
  std::printf("%d %d\n", (int)s.ends_with(std::string_view()), (int)s.ends_with("abcd"));
}
