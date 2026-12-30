#include <format>
#include <filesystem>
#include <string>
#include <cstdio>
// P2845R8: std::formatter<std::filesystem::path>
int main() {
  std::filesystem::path p("/a/b/\"q\"\\x.txt");
  std::string s = std::format("{}", p);
  std::string s2 = std::format("{:?}", p);       // debug format: escaped & quoted
  printf("%s|%s|%zu\n", s.c_str(), s2.c_str(), s.size());
  return 0;
}
