#include <cwchar>
#include <iostream>
int main() {
  wchar_t w[] = L"abcd";
  wchar_t* p = std::wmemchr(w, L'c', 4);
  std::wcout << (p ? (int)(p - w) : -1) << L"\n";
  return (p == w + 2) ? 0 : 1;
}
