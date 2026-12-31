#include <string_view>
#include <cstdio>
int main(){
  std::string_view s = "hello world";
  std::printf("%d %d %d\n", (int)s.ends_with("world"), (int)s.ends_with('d'), (int)s.ends_with("hello"));
}
