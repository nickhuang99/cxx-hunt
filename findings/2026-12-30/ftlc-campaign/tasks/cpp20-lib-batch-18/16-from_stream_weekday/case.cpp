// from_stream(weekday) (C++20, P0355R7) — ISO [time.cal.wd.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { weekday v{}; std::istringstream i("Tue"); auto& r = from_stream(i, "%a", v);
    printf("ok=%d,%d,%u,%u|", (int)(&r == &i), (int)i.fail(), v.c_encoding(), v.iso_encoding()); }
  { weekday v{}; std::istringstream i("Sunday"); from_stream(i, "%A", v); printf("A=%d,%u|", (int)i.fail(), v.c_encoding()); }
  { weekday v{}; std::istringstream i("4"); from_stream(i, "%w", v); printf("w=%d,%u|", (int)i.fail(), v.c_encoding()); }
  { weekday v{}; std::istringstream i("7"); from_stream(i, "%u", v); printf("u7=%d,%u,%u|", (int)i.fail(), v.c_encoding(), v.iso_encoding()); }
  // 边界：7 用 %w（0-6）应失败，0 用 %u（1-7）应失败
  { weekday v{3}; std::istringstream i("8"); from_stream(i, "%w", v); printf("w8=%d,%u|", (int)i.fail(), v.c_encoding()); }
  { weekday v{3}; std::istringstream i("0"); from_stream(i, "%u", v); printf("u0=%d,%u|", (int)i.fail(), v.c_encoding()); }
  // 名称 + 后续字母：ISO Table 134 说 %a 是"full or abbreviated name"，出现不匹配名应 fail
  { weekday v{}; std::istringstream i("Funday"); from_stream(i, "%A", v); printf("bad=%d|", (int)i.fail()); }
  // 日历可推导的 weekday（%F / %Y-%j）：gcc/clang 用日历算 weekday；ftlc 的 __ftl_parse_store(weekday) 只认 c.wd
  { weekday v{}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v); printf("F=%d,%u|", (int)i.fail(), v.c_encoding()); }
  { weekday v{}; std::istringstream i("2024-065"); from_stream(i, "%Y-%j", v); printf("j=%d,%u|", (int)i.fail(), v.c_encoding()); }
  printf("\n");
  return 0;
}
