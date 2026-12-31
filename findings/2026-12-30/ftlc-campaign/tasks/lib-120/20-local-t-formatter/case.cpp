#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::local_time<std::chrono::seconds> t{std::chrono::seconds{0}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }
