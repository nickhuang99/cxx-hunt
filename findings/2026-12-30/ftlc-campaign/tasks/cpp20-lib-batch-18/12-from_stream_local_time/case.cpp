// from_stream(local_time) (C++20, P0355R7) — ISO [time.clock.local]/5
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local_t/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
#include <string>
using namespace std::chrono;
int main(){
  { local_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); auto& r = from_stream(i, "%F %T", v);
    printf("ok=%d,%d,%lld|", (int)(&r == &i), (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { local_time<milliseconds> v{}; std::istringstream i("2024-03-05 12:00:00.500"); from_stream(i, "%F %T", v);
    printf("ms=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // %Z abbrev 输出；%z offset 输出且 local_time 不被偏移（ISO：local_time 忽略 offset）
  { local_time<seconds> v{}; std::string ab; std::istringstream i("2024-03-05 12:00:00 UTC"); from_stream(i, "%F %T %Z", v, &ab);
    printf("z=%d,%s,%lld|", (int)i.fail(), ab.c_str(), (long long)v.time_since_epoch().count()); }
  { local_time<seconds> v{}; minutes off{0}; std::istringstream i("2024-03-05 12:00:00 +0300");
    from_stream(i, "%F %T %z", v, static_cast<std::string*>(nullptr), &off);
    printf("of=%d,%lld,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count(), (long long)off.count()); }
  // 日期部分只有 %F
  { local_time<seconds> v{}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v);
    printf("date=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // 边界失败：非法日期 / 失败不改
  { local_time<seconds> v{}; std::istringstream i("2023-02-29"); from_stream(i, "%F", v); printf("bad=%d|", (int)i.fail()); }
  { local_time<seconds> v{seconds(777)}; std::istringstream i("bad"); from_stream(i, "%F", v);
    printf("nochange=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  printf("\n");
  return 0;
}
