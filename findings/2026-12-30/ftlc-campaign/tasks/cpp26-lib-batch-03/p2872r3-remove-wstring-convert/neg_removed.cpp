#include <locale>
#include <string>
#include <cstdio>
// P2872R3 negative probe: std::wstring_convert is removed in C++26 (must be ill-formed)
int main() {
  std::wstring_convert<std::codecvt_utf8<wchar_t>> c;
  std::string s = c.to_bytes(L"hi");
  printf("%s\n", s.c_str());
  return 0;
}
