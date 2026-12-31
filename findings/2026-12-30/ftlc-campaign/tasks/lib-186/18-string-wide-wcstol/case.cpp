#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  const wchar_t* ws = L"0x1f";
  wchar_t* end = 0;
  long v = std::wcstol(ws, &end, 16);
  std::wcout << v << L" " << (long)(end - ws) << L"\n";
  return (v == 31 && end - ws == 4) ? 0 : 1;
}
