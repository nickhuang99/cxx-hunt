#include <string>
#include <cstdio>
int main(){ std::string s = "a1b2a3";
  auto n = std::erase(s, 'a');
  auto m = std::erase_if(s, [](char c){ return c == '2'; });
  printf("%zu %zu [%s]\n", n, m, s.c_str()); }
