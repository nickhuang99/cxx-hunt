// P2291R3 constexpr for integral overloads of std::to_chars() and std::from_chars()
#include <charconv>
#include <cstdio>
constexpr bool check(){
  char buf[16];
  auto r = std::to_chars(buf, buf+16, 12345);
  if (r.ec != std::errc{} || r.ptr - buf != 5) return false;
  int v = 0;
  auto r2 = std::from_chars(buf, r.ptr, v);
  if (r2.ec != std::errc{} || v != 12345) return false;
  unsigned u = 0;
  const char hex[] = "ff";
  auto r3 = std::from_chars(hex, hex+2, u, 16);
  if (r3.ec != std::errc{} || u != 255) return false;
  auto r4 = std::to_chars(buf, buf+16, 255, 16);
  return r4.ptr == buf+2 && buf[0]=='f' && buf[1]=='f';
}
static_assert(check());
int main(){ printf("constexpr_ok=%d\n", (int)check()); return 0; }
