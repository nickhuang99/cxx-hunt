#include <string>
#include <cstdio>
int main(){ std::string s = "hello world";
  printf("%d %d %d %d\n", (int)s.starts_with("hello"), (int)s.starts_with("world"),
    (int)s.starts_with('h'), (int)s.starts_with(std::string("hell"))); }
