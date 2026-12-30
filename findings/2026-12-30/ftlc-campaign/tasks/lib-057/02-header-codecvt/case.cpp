#include <codecvt>
#include <locale>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
  std::string s = conv.to_bytes(L"hi");
  std::cout << s << "\n";
  return s == "hi" ? 0 : 1;
}
