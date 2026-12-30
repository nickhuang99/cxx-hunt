#include <codecvt>
#include <locale>
#include <cstdio>
int main(){
  // P2871R3: deprecated Unicode conversion facets (codecvt_utf8 etc.) removed in C++26
  std::wstring_convert<std::codecvt_utf8<wchar_t>> cvt;
  auto b = cvt.to_bytes(L"hi");
  printf("%zu %s\n", b.size(), b.c_str());
}
