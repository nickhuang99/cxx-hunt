// from_stream(utc_time) (C++20, P0355R7) — ISO [time.clock.utc.nonmembers]/3
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { utc_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); auto& r = from_stream(i, "%F %T", v);
    printf("ok=%d,%d,%lld|", (int)(&r == &i), (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { utc_time<milliseconds> v{}; std::istringstream i("2024-03-05 12:00:00.250"); from_stream(i, "%F %T", v);
    printf("ms=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { utc_time<seconds> v{}; std::istringstream i("2023-02-29"); from_stream(i, "%F", v); printf("bad=%d|", (int)i.fail()); }
  { utc_time<seconds> v{seconds(777)}; std::istringstream i("x"); from_stream(i, "%F", v);
    printf("nochange=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  // parse manipulator 走同一入口
  { utc_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); i >> parse("%F %T", v);
    printf("parse=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  printf("\n");
  return 0;
}
