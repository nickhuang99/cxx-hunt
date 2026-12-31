#include <charconv>
#include <cstdio>
#include <cstring>
int main(){ char b[32]; auto r1 = std::to_chars(b, b+32, 12345);
  char v[32]; std::memcpy(v, b, r1.ptr-b); std::printf("int=%.*s ", (int)(r1.ptr-b), v);
  int x=0; auto r2 = std::from_chars(b, r1.ptr, x); std::printf("back=%d ok=%d\n", x, (int)(r2.ec==std::errc{})); }
