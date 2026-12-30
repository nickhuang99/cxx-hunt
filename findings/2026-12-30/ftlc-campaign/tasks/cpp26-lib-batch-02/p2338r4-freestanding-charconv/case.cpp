// P2338R4: char_traits / errc / <charconv> / <cstdlib> / <cstring> / <cwchar> freestanding
#include <charconv>
#include <cerrno>
#include <system_error>
#include <cstring>
#include <cstdio>
int main(){
  char buf[16];
  auto r = std::to_chars(buf, buf + 16, 42);
  *r.ptr = 0;
  int v = 0;
  auto r2 = std::from_chars(buf, r.ptr, v);
  printf("%s %d ec=%d errc=%d len=%zu\n", buf, v, (int)r2.ec, (int)std::errc::invalid_argument, (size_t)std::char_traits<char>::length(buf));
}
