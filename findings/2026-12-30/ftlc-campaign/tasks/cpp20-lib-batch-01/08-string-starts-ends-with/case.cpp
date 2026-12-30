#include <string>
#include <string_view>
#include <cstdio>
int main() {
  std::string s = "hello world";
  std::string_view sv = "hello world";
  printf("%d %d %d %d %d %d\n", (int)s.starts_with("hello"), (int)s.ends_with("world"),
         (int)s.starts_with('h'), (int)s.ends_with('d'),
         (int)sv.starts_with("he"), (int)sv.ends_with(std::string_view("rld")));
  printf("%d %d %d\n", (int)s.starts_with(""), (int)s.starts_with("hello world!!"),
         (int)std::string("").starts_with(""));
  return 0;
}
