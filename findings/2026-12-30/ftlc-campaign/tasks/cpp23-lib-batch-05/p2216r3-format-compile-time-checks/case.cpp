// P2216R3: compile-time format string checks (valid strings + consteval format_string)
#include <format>
#include <cstdio>
#include <string>
int main(){
  std::string a = std::format("{} {}", 1, 2);
  std::format_string<int> fs = "v={}";
  std::string b = std::format(fs, 7);
  int x = 7, y = 9;
  std::string c = std::vformat("{1}/{0}", std::make_format_args(x, y));
  printf("[%s] [%s] [%s]\n", a.c_str(), b.c_str(), c.c_str());
}
