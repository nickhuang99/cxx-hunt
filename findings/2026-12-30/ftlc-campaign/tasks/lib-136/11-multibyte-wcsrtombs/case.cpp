#include <cwchar>
#include <cstdio>
int main(){
  const wchar_t src[] = L"ab";
  const wchar_t* p = src;
  char out[8] = {};
  std::mbstate_t st{};
  size_t n = std::wcsrtombs(out, &p, sizeof out, &st);
  std::printf("n=%zu out=%s null=%d\n", n, out, (int)(p == nullptr));
}
