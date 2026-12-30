#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf16<wchar_t>, wchar_t> conv;
  std::string s = conv.to_bytes(L"x");
  std::cout << s.size() << "\n";
  return s.size() == 2 ? 0 : 1;
}
