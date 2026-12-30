// header/string — <string> exposes std::basic_string/char_traits and the stoi..stold family (C++11)
#include <string>
#include <cstdio>
#include <cstddef>
int main(){
  std::string a="ab", b=a+"cd";
  std::wstring w=L"W";
  std::printf("len=%zu wlen=%zu cmp=%d npos=%d slen_t=%d\n", b.size(), w.size(), (int)(a==std::string("ab")), (int)(std::string::npos==(std::size_t)-1), (int)sizeof(std::size_t));
  std::printf("to=%d\n", (int)std::string("x").find('y')==(int)std::string::npos);
  std::string s=std::to_string(42); std::printf("to_string=%s stoi=%d\n", s.c_str(), std::stoi("7"));
  std::printf("u16ok=%d u32ok=%d\n", (int)(std::u16string(u"hi").size()==2), (int)(std::u32string(U"hi").size()==2));
  return 0;
}
