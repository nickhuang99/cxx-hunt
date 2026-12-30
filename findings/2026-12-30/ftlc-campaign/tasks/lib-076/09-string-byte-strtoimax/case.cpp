// DUPLICATE of lib-076/08-string-byte-strtoimax (same page 'string/byte/strtoimax', re-run in this batch)

// string/byte/strtoimax — std::strtoimax / strtoumax (C++11 [cinttypes])
#include <cinttypes>
#include <cerrno>
#include <cstdio>
int main(){
  char* end;
  intmax_t a=std::strtoimax("-1234567890123",&end,10);
  uintmax_t b=std::strtoumax("18446744073709551615",&end,10);
  std::printf("a=%jd b=%ju\n", a, b);
  errno=0; intmax_t c=std::strtoimax("zzz",&end,10);
  std::printf("c=%jd end0=%d erange=%d\n", c, *end, errno==ERANGE);
  return 0;
}
