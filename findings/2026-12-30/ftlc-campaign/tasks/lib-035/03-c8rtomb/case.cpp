#include <cuchar>
#include <cstdio>
#include <clocale>
int main(){
  std::setlocale(LC_ALL, "C.UTF-8");
  char out[8] = {}; std::mbstate_t st{};
  char8_t u = u8'B';
  size_t r = std::c8rtomb(out, u, &st);
  printf("%zu %d\n", r, (int)out[0]); }
