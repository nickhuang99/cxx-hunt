// from_stream(year) (C++20, P0355R7) — ISO [time.cal.year.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { year v{}; std::istringstream i("2024"); auto& r = from_stream(i, "%Y", v);
    printf("ok=%d,%d,%d,%d|", (int)(&r == &i), (int)i.fail(), (int)v, (int)v.ok()); }
  { year v{}; std::istringstream i("24"); from_stream(i, "%y", v); printf("y2=%d,%d|", (int)i.fail(), (int)v); }
  { year v{}; std::istringstream i("68"); from_stream(i, "%y", v); printf("y68=%d,%d|", (int)i.fail(), (int)v); }
  { year v{}; std::istringstream i("69"); from_stream(i, "%y", v); printf("y69=%d,%d|", (int)i.fail(), (int)v); }
  { year v{}; std::istringstream i("24"); from_stream(i, "%y", v); printf("y24=%d,%d|", (int)i.fail(), (int)v); }
  // 世纪 + 两位年
  { year v{}; std::istringstream i("20 24"); from_stream(i, "%C %y", v); printf("cy=%d,%d|", (int)i.fail(), (int)v); }
  // 宽度 %4Y
  { year v{}; std::istringstream i("20245"); from_stream(i, "%4Y", v); printf("w4=%d,%d,%d|", (int)i.fail(), (int)v, (int)i.peek()); }
  // 边界：非法 → failbit，失败不改目标
  { year v{1999}; std::istringstream i("abcd"); from_stream(i, "%Y", v);
    printf("bad=%d,%d|", (int)i.fail(), (int)v); }
  { year v{1999}; std::istringstream i(" 2024"); from_stream(i, "%Y", v);
    printf("sp=%d,%d|", (int)i.fail(), (int)v); }
  // 目标类型不能表示的字段（ISO [time.parse]/16）：year 只吃 %Y 再带 %m 应 fail
  { year v{1999}; std::istringstream i("2024-03"); from_stream(i, "%Y-%m", v);
    printf("extra=%d,%d|", (int)i.fail(), (int)v); }
  printf("\n");
  return 0;
}
