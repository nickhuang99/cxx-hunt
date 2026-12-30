#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::codecvt_mode m = std::codecvt_mode::little_endian;
  std::wstring_convert<std::codecvt_utf16<wchar_t, 0x10ffff, (std::codecvt_mode)3>, wchar_t> conv;
  std::string s = conv.to_bytes(L"z");
  std::cout << (m == std::codecvt_mode::little_endian) << " " << s.size() << "\n";
  return s.size() == 2 ? 0 : 1;
}
