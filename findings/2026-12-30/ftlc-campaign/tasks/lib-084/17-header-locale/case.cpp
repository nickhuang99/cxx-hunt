// header/locale — <locale>: locale("C"), use_facet<ctype<char>>, numpunct, isalpha via locale (C++11)
#include <locale>
#include <cstdio>
#include <cctype>
int main(){
  std::locale loc("C");
  const std::ctype<char>& ct=std::use_facet<std::ctype<char>>(loc);
  std::printf("alpha=%d digit=%d upper=%c\n", (int)ct.is(std::ctype_base::alpha, 'a'), (int)ct.is(std::ctype_base::digit, '5'), ct.toupper('q'));
  std::printf("name=%s\n", loc.name().c_str());
  std::printf("global=%d\n", (int)(std::locale()==std::locale::classic()));
  return 0;
}
