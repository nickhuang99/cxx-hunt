#include <string>
#include <string_view>
#include <cstdio>
int main(){
  std::wstring w = L"ab";
  w.append_range(std::wstring_view(L"XY"));
  std::printf("%zu\n", w.size());
}
