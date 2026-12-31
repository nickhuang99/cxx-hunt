#include <cuchar>
#include <cstdio>
#include <climits>
int main(){
  std::mbstate_t st{};
  char buf[MB_LEN_MAX] = {};
  size_t n = std::c8rtomb(buf, char8_t('a'), &st);
  std::printf("n=%d c=%c\n", (int)(n == 1), buf[0]);
}
