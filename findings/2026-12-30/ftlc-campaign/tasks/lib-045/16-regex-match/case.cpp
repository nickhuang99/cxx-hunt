// std::regex_match (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/regex/regex_match.html
#include <regex>
#include <cstdio>
int main(){ std::string s = "abc123"; std::smatch m; bool b = std::regex_match(s, m, std::regex("([a-z]+)([0-9]+)"));
  printf("%d %zu %d\n", (int)b, m.size(), (int)(m[2].str() == "123")); return 0; }
