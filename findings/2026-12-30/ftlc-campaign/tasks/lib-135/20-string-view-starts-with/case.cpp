#include <string_view>
#include <cstdio>
int main(){
  std::string_view s = "foobar";
  std::printf("%d %d %d\n", (int)s.starts_with("foo"), (int)s.starts_with('f'), (int)s.starts_with("bar"));
}
