// string/wide/wctype — std::wctype / towctrans family: wctype("alpha")/iswalpha/towlower (C++11 [cwctype])
#include <cwctype>
#include <cwchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL,"C");
  wctype_t t=std::wctype("alpha");
  std::printf("t=%d a=%d 1=%d\n", (int)(t!=0), (int)std::iswctype(L'a', t)!=0, (int)std::iswctype(L'1', t)!=0);
  std::printf("upper=%d lower=%d case=%d\n", std::iswupper(L'A')!=0, std::iswlower(L'a')!=0, (int)std::towlower(L'A')==(int)L'a');
  wctrans_t tr=std::wctrans("tolower");
  std::printf("tr=%d x=%d\n", (int)(tr!=0), (int)std::towctrans(L'B', tr)==(int)L'b');
  return 0;
}
