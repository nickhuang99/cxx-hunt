#include <string_view>
#include <cstdio>
int main(){ std::string_view s = "hello.cpp";
  std::printf("%d %d %d\n", (int)s.ends_with(".cpp"), (int)s.ends_with('p'), (int)s.ends_with(std::string_view("x"))); }
