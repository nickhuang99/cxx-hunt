#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  const char s[] = "A";
  char8_t out[4] = {}; std::mbstate_t st{};
  size_t r = std::mbrtoc8(out, s, sizeof(s) - 1, &st);
  printf("%zu %d\n", r, (int)out[0]); }
