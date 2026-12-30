#include <cstdlib>
#include <cwchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const wchar_t* p = L"hi";
  char out[16] = {}; std::mbstate_t st{};
  size_t r = std::wcsrtombs(out, &p, sizeof(out), &st);
  printf("%zu %s\n", r, out); }
