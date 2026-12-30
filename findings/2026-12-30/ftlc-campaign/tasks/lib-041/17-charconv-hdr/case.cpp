// header <charconv> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/charconv.html
#include <charconv>
#include <cstring>
#include <cstdio>
int main(){ char buf[32]; auto r = std::to_chars(buf, buf+32, 12345); *r.ptr = 0;
  int v=0; auto f = std::from_chars(buf, r.ptr, v);
  printf("%s %d %d\n", buf, v, (int)(f.ec == std::errc())); return 0; }
