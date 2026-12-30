// P0067R5 Elementary string conversions: std::to_chars / std::from_chars
#include <charconv>
#include <cstdio>
#include <cstring>
#include <system_error>
#include <cmath>
int main(){
  char buf[64];
  // integers, various bases
  auto r = std::to_chars(buf, buf+sizeof buf, 255, 16);
  std::printf("hex rc=%d val=%.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+sizeof buf, -42);
  std::printf("dec rc=%d val=%.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+sizeof buf, 5, 2);
  std::printf("bin rc=%d val=%.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  // no space -> value_too_large
  char tiny[2];
  r = std::to_chars(tiny, tiny+2, 12345);
  std::printf("overflow rc=%d\n", (int)r.ec);
  // from_chars
  int v = 0; const char* s = "1234xyz";
  auto fr = std::from_chars(s, s+std::strlen(s), v);
  std::printf("from rc=%d v=%d rest=%.*s\n", (int)fr.ec, v, (int)(fr.ptr-s), s);
  double d = 0; const char* ds = "-3.25e1";
  auto fd = std::from_chars(ds, ds+std::strlen(ds), d);
  std::printf("fromd rc=%d d=%.2f\n", (int)fd.ec, d);
  // float to_chars shortest round-trip (general)
  r = std::to_chars(buf, buf+sizeof buf, 3.141592653589793);
  std::printf("d2s rc=%d val=%.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  // invalid argument
  int bad = 0; const char* bs = "12a";
  auto fb = std::from_chars(bs, bs+3, bad);
  std::printf("badd rc=%d v=%d\n", (int)fb.ec, bad);
  return 0;
}
