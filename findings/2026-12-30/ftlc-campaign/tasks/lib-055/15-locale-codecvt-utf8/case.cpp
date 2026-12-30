#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::locale loc = std::locale::classic();
  bool ok = std::has_facet<std::codecvt_utf8<wchar_t>>(std::locale::classic());
  std::wstring_convert<std::codecvt_utf8<wchar_t>> c;
  std::string s = c.to_bytes(L"abc");
  (void)loc;
  std::cout << s << " " << ok << "\n";
  return s == "abc" ? 0 : 1;
}
