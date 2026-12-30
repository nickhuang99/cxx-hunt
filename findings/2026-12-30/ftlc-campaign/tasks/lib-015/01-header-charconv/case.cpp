#include <charconv>
#include <cstdio>
int main(){
  char buf[64];
  auto r = std::to_chars(buf, buf + 64, 12345);
  int v = 0;
  auto f = std::from_chars(buf, r.ptr, v);
  const char bad[] = "12x";
  int w = 0;
  auto e = std::from_chars(bad, bad + 3, w);
  printf("%d %d %d %d %d\n", (int)(r.ptr - buf), (int)(f.ec == std::errc()), v, (int)(e.ec != std::errc()), (int)(e.ptr - bad));
}
