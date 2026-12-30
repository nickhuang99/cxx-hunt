// from_stream(sys_time) (C++20, P0355R7) — ISO [time.clock.system.nonmembers]/6
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/system_clock/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
using namespace std::chrono;
int main(){
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); auto& r = from_stream(i, "%F %T", v);
    printf("ok=%d,%d,%lld|", (int)(&r == &i), (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v);
    printf("date=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { sys_time<milliseconds> v{}; std::istringstream i("2024-03-05 12:00:00.123"); from_stream(i, "%F %T", v);
    printf("ms=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { sys_time<nanoseconds> v{}; std::istringstream i("2024-03-05 12:00:00.123456789"); from_stream(i, "%F %T", v);
    printf("ns=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // %z 偏移 + offset 输出，%Z abbrev 输出
  { sys_time<seconds> v{}; std::string ab; minutes off{0};
    std::istringstream i("2024-03-05 12:00:00 +0200 America/New_York");
    from_stream(i, "%F %T %z %Z", v, &ab, &off);
    printf("zo=%d,%lld,%lld,%s|", (int)i.fail(), (long long)v.time_since_epoch().count(), (long long)off.count(), ab.c_str()); }
  // 负偏移
  { sys_time<seconds> v{}; minutes off{0};
    std::istringstream i("2024-03-05 12:00:00 -0530");
    from_stream(i, "%F %T %z", v, static_cast<std::string*>(nullptr), &off);
    printf("neg=%d,%lld,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count(), (long long)off.count()); }
  // 边界：闰年 02-29 成功；非闰年 02-29 失败；月份 13 失败；24 时 失败
  { sys_time<seconds> v{}; std::istringstream i("2024-02-29"); from_stream(i, "%F", v); printf("leap=%d|", (int)i.fail()); }
  { sys_time<seconds> v{}; std::istringstream i("2023-02-29"); from_stream(i, "%F", v); printf("noleap=%d|", (int)i.fail()); }
  { sys_time<seconds> v{}; std::istringstream i("2024-13-01"); from_stream(i, "%F", v); printf("m13=%d|", (int)i.fail()); }
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05 24:00:00"); from_stream(i, "%F %T", v); printf("h24=%d|", (int)i.fail()); }
  // 失败不改目标值
  { sys_time<seconds> sentinel{seconds(777)}; std::istringstream i("bad"); from_stream(i, "%F", sentinel);
    printf("nochange=%d,%lld|", (int)i.fail(), (long long)sentinel.time_since_epoch().count()); }
  // %S 60 对 sys_time（非闰秒）应失败
  { sys_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:60"); from_stream(i, "%F %T", v); printf("s60=%d|", (int)i.fail()); }
  printf("\n");
  return 0;
}
