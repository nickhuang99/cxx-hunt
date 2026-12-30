// from_stream(year_month) (C++20, P0355R7) — ISO [time.cal.ym.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year_month/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { year_month v{}; std::istringstream i("2024-03"); auto& r = from_stream(i, "%Y-%m", v);
    printf("ok=%d,%d,%d,%u,%d|", (int)(&r == &i), (int)i.fail(), (int)v.year(), (unsigned)v.month(), (int)v.ok()); }
  { year_month v{}; std::istringstream i("2024 Feb"); from_stream(i, "%Y %b", v);
    printf("b=%d,%d,%u|", (int)i.fail(), (int)v.year(), (unsigned)v.month()); }
  { year_month v{}; std::istringstream i("2024 February"); from_stream(i, "%Y %B", v);
    printf("B=%d,%d,%u|", (int)i.fail(), (int)v.year(), (unsigned)v.month()); }
  // 边界：月份 0/13 非法；缺 year 非法；失败不改目标
  { year_month v{year{2001},month{2}}; std::istringstream i("2024-13"); from_stream(i, "%Y-%m", v);
    printf("m13=%d,%d,%u,%d|", (int)i.fail(), (int)v.year(), (unsigned)v.month(), (int)v.ok()); }
  { year_month v{year{2001},month{2}}; std::istringstream i("2024-00"); from_stream(i, "%Y-%m", v);
    printf("m0=%d|", (int)i.fail()); }
  { year_month v{year{2001},month{2}}; std::istringstream i("03"); from_stream(i, "%m", v);
    printf("nomonthonly=%d,%d,%u|", (int)i.fail(), (int)v.year(), (unsigned)v.month()); }
  // 目标类型不能表示的多余字段
  { year_month v{year{2001},month{2}}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v);
    printf("extra=%d,%d,%u|", (int)i.fail(), (int)v.year(), (unsigned)v.month()); }
  printf("\n");
  return 0;
}
