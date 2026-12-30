// string/wide/wcstof — std::wcstof / wcstod / wcstold (C++11 [cwchar])
#include <cwchar>
#include <cerrno>
#include <cstdio>
#include <cmath>
int main(){
  wchar_t* end;
  float f=std::wcstof(L"1.5abc",&end); double d=std::wcstod(L"-2.5e1",&end); long double ld=std::wcstold(L"0.125",&end);
  std::printf("f=%g d=%g ld=%g\n",(double)f,d,(double)ld);
  errno=0; double inf=std::wcstod(L"1e999",&end);
  std::printf("inf=%d erange=%d nan=%d\n", std::isinf(inf), errno==ERANGE, std::isnan(std::wcstod(L"nan",&end)));
  return 0;
}
