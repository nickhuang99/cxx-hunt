#include <cuchar>
#include <iostream>
int main() {
  const char* s = "A";
  char16_t c16;
  std::mbstate_t st{};
  std::mbrtoc16(&c16, s, 1, &st);
  char buf[8]; std::mbstate_t st2{};
  size_t n = std::c16rtomb(buf, c16, &st2);
  std::cout << (int)c16 << " " << (int)(unsigned char)buf[0] << " " << (n > 0) << "\n";
  return (c16 == u'A' && (unsigned char)buf[0] == 'A') ? 0 : 1;
}
