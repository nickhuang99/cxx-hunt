#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8<char32_t>, char32_t> conv;
  std::string s = conv.to_bytes(U"hi");
  std::u32string w = conv.from_bytes(s);
  std::cout << s << " " << (w == U"hi") << "\n";
  return (w == U"hi") ? 0 : 1;
}
