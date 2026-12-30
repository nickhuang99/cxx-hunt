#include <regex>
#include <cstdio>
int main(){ std::cmatch m; std::regex_search("xabcy", m, std::regex("(abc)"));
  printf("%d %d %zu\n", (int)(m[1] == m[1]), (int)m[1].compare("abc"), (size_t)m[1].length()); }
