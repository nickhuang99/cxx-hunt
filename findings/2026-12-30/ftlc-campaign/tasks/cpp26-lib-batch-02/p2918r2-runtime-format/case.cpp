#include <format>
#include <cstdio>
#include <string>
int main(){
  std::string fmt = "{}";
  auto s = std::format(std::runtime_format(fmt), 42);
  printf("%s\n", s.c_str());
}
