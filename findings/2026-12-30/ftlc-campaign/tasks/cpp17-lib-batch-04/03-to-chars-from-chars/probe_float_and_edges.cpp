// edge probe: to_chars/from_chars float formats, error codes, base bounds
#include <charconv>
#include <cstdio>
#include <cstring>
#include <cmath>
#include <limits>
#include <system_error>
int main(){
  char buf[128]; std::error_code ec;
  auto r = std::to_chars(buf, buf+128, 0.1, std::chars_format::fixed, 3);
  std::printf("fixed %d %.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+128, 12345.6789, std::chars_format::scientific, 2);
  std::printf("sci %d %.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+128, 0.0001, std::chars_format::general);
  std::printf("gen %d %.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+128, std::numeric_limits<double>::infinity());
  std::printf("inf %d %.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  r = std::to_chars(buf, buf+128, std::numeric_limits<double>::quiet_NaN());
  std::printf("nan %d %.*s\n", (int)r.ec, (int)(r.ptr-buf), buf);
  double d=0; const char* s="-1e400";
  auto f = std::from_chars(s, s+std::strlen(s), d);
  std::printf("outrange ec=%d d=%g\n", (int)f.ec, d);
  int v=0; const char* p="+12";
  auto g = std::from_chars(p, p+3, v);
  std::printf("plus ec=%d v=%d\n", (int)g.ec, v);
  const char* empty=""; auto h = std::from_chars(empty, empty, v);
  std::printf("empty ec=%d\n", (int)h.ec);
  return 0;
}
