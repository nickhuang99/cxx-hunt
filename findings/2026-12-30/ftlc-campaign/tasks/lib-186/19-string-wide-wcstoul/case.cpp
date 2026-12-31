#include <cwchar>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  const wchar_t* ws = L"98765";
  unsigned long v = std::wcstoul(ws, 0, 10);
  std::wcout << v << L"\n";
  return v == 98765UL ? 0 : 1;
}
