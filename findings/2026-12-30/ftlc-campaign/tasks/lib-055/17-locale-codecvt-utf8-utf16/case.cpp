#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::wstring_convert<std::codecvt_utf8_utf16<char16_t>, char16_t> conv;
  std::u16string u = conv.from_bytes("ok");
  std::cout << u.size() << " " << ((char)('a'+(u[0]-'a'))) << "\n";
  return (u.size() == 2 && u[0] == u'o' && u[1] == u'k') ? 0 : 1;
}
