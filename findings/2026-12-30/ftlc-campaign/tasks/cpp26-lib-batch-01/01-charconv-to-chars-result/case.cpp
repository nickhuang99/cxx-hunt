#include <charconv>
#include <cstdio>
#include <system_error>
int main(){
  char b[32];
  auto ok = std::to_chars(b, b+4, 123456);   // truncation -> ec == value_too_large
  std::printf("trunc=%d ec=%d\n", (int)(bool)ok, (int)ok.ec);
  auto ok2 = std::to_chars(b, b+32, 42);
  std::printf("num=%d len=%d val=%.*s\n", (int)(bool)ok2, (int)(ok2.ptr-b), (int)(ok2.ptr-b), b);
}
