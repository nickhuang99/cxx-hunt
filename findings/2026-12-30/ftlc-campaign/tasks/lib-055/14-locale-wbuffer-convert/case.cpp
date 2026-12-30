#include <locale>
#include <codecvt>
#include <iostream>
int main() {
  std::wbuffer_convert<std::codecvt_utf8<wchar_t>> conv(std::cout.rdbuf());
  std::wostream os(&conv);
  os << L"hi" << std::flush;
  std::cout << "\n";
  return 0;
}
