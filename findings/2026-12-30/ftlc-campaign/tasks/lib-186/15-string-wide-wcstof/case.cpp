#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  wchar_t* end = 0;
  const wchar_t* ws = L"2.5xyz";
  float f = std::wcstof(ws, &end);
  std::wcout << f << L" " << (long)(end - ws) << L"\n";
  return (f == 2.5f && end - ws == 3) ? 0 : 1;
}
