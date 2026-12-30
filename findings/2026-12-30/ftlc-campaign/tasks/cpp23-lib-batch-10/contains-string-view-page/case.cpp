#include <string_view>
#include <cstdio>
int main(){
  // wide string_view contains + embedded NUL
  std::wstring_view w = L"wide wide";
  std::printf("%d%d ", (int)w.contains(L'w'), (int)w.contains(L"de w"));
  std::string_view nul("a\0b", 3);
  std::printf("%d%d ", (int)nul.contains(std::string_view("a\0b", 3)), (int)nul.contains('\0'));
  // pointer overload with terminator semantics
  std::string_view v = "abc";
  std::printf("%d%d\n", (int)v.contains("c"), (int)v.contains(""));
}
