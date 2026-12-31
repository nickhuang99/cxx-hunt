#include <cwchar>
#include <cinttypes>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  wchar_t* end = 0;
  const wchar_t* ws = L"-55end";
  std::intmax_t v = std::wcstoimax(ws, &end, 10);
  std::wcout << v << L" " << (long)(end - ws) << L"\n";
  return (v == -55 && end - ws == 3) ? 0 : 1;
}
