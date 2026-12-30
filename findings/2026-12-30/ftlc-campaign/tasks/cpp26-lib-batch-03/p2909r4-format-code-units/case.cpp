#include <format>
#include <cstdio>
#include <string>
// P2909R4: formatting of code units (char/wchar_t/char8_t/char16_t/char32_t) as integers
int main() {
  std::string a = std::format("{:d}", (char)'A');
  std::string b = std::format("{:#x}", (unsigned char)0xff);
  std::string c = std::format("{:d}", (wchar_t)L'B');
  std::string d = std::format("{:d}", (char16_t)u'C');
  std::string e = std::format("{:d}", (char32_t)U'D');
  std::string f = std::format("{:d}", (char8_t)u8'E');
  std::string g = std::format("{}", 'Z');       // default format still character
  printf("%s %s %s %s %s %s %s\n", a.c_str(), b.c_str(), c.c_str(), d.c_str(), e.c_str(), f.c_str(), g.c_str());
  return 0;
}
