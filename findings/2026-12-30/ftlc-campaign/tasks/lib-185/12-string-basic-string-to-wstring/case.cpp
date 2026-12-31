#include <string>
#include <iostream>
int main() {
  std::wstring w = std::to_wstring(123);
  std::wcout << w << L" " << w.size() << L"\n";
  return (w == L"123" && w.size() == 3) ? 0 : 1;
}
