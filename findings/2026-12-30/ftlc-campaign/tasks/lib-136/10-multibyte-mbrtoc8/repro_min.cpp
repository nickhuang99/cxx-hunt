#include <cuchar>
#include <cstdio>
int main(){
  std::mbstate_t st{};
  char8_t c = 0;
  const char s[] = "a";
  size_t r = std::mbrtoc8(&c, s, 1, &st);
  std::printf("r=%d c=%d\n", (int)r, (int)c);
}
