#include <cwchar>
#include <cstring>
#include <iostream>
int main() {
  const wchar_t* w = L"hello";
  std::wcout << std::wcslen(w) << L" " << std::wcscmp(w, L"hello") << L"\n";
  return (std::wcslen(w) == 5 && std::wcscmp(w, L"hello") == 0) ? 0 : 1;
}
