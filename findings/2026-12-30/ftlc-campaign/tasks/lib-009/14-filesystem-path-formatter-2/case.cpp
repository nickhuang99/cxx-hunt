#include <filesystem>
#include <format>
#include <cstdio>
int main(){ auto s = std::format("{:?}", std::filesystem::path("a b"));
  printf("[%s]\n", s.c_str()); }
