#include <chrono>
#include <format>
#include <string>
#include <cstdio>
int main(){ std::chrono::file_time<std::chrono::seconds> t{std::chrono::seconds{100}};
  std::string s = std::format("{:%Y-%m-%d}", t);
  std::printf("%s\n", s.c_str()); }
