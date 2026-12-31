#include <cwchar>
#include <cinttypes>
#include <clocale>
#include <iostream>
int main() {
  std::setlocale(LC_ALL, "C");
  std::intmax_t v = std::wcstoimax(L"1234567", 0, 10);
  std::wcout << v << L"\n";
  return v == 1234567 ? 0 : 1;
}
