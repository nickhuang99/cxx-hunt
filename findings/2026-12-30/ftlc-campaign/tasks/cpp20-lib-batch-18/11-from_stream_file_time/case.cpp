// from_stream(file_time) (C++20, P0355R7) — ISO [time.clock.file.nonmembers]/2
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file_clock/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { file_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); auto& r = from_stream(i, "%F %T", v);
    printf("ok=%d,%d,%lld|", (int)(&r == &i), (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { file_time<milliseconds> v{}; std::istringstream i("2024-03-05 12:00:00.250"); from_stream(i, "%F %T", v);
    printf("ms=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { file_time<seconds> v{}; std::istringstream i("2023-02-29"); from_stream(i, "%F", v); printf("bad=%d|", (int)i.fail()); }
  { file_time<seconds> v{seconds(777)}; std::istringstream i("x"); from_stream(i, "%F", v);
    printf("nochange=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  { file_time<seconds> v{}; std::istringstream i("2024-03-05 12:00:00"); i >> parse("%F %T", v);
    printf("parse=%d,%lld|", (int)i.fail(), (long long)v.time_since_epoch().count()); }
  printf("\n");
  return 0;
}
