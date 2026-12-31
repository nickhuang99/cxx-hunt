#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  const wchar_t* ws = L"0xFFFF";
  wchar_t* end = 0;
  unsigned long v = std::wcstoul(ws, &end, 16);
  std::wcout << v << L" " << (long)(end - ws) << L"\n";
  return (v == 65535UL && end - ws == 6) ? 0 : 1;
}
