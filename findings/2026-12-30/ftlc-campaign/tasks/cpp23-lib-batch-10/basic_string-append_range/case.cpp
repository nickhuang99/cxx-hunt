#include <string>
#include <vector>
#include <cstdio>
int main(){
  std::string s = "ab";
  std::vector<char> v{'c','d'};
  std::string& r = s.append_range(v);
  std::printf("%s|%d ", s.c_str(), (int)(&r == &s));
  // basic_string<CharT> is a template for every CharT: wchar_t must have append_range too
  std::wstring w = L"ab";
  w.append_range(std::wstring_view(L"XY"));
  std::printf("%zu\n", w.size());
}
