#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::sys_info si{};
  std::string s = std::format("{}", si);
  std::printf("%d\n", (int)!s.empty()); }
