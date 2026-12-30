#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const char s[] = "A";
  char32_t out[4] = {}; std::mbstate_t st{};
  size_t r = std::mbrtoc32(out, s, sizeof(s) - 1, &st);
  printf("%zu %u\n", r, (unsigned)out[0]); }
