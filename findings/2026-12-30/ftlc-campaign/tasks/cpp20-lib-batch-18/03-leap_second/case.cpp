// leap_second (C++20, P0355R7) — tzdb.leap_seconds 的成员：date()/比较运算
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/leap_second.html
// ISO [time.zone.leap]
#include <chrono>
#include <cstdio>
using namespace std::chrono;
int main(){
  const auto& db = get_tzdb();
  const auto& ls = db.leap_seconds;
  printf("n=%zu|", ls.size());
  if (ls.size() >= 2) {
    const leap_second& a = ls.front();   // 1972-06-30 23:59:60 附近
    const leap_second& b = ls.back();    // 2016-12-31 23:59:60 附近
    printf("dates=%lld,%lld|", (long long)a.date().time_since_epoch().count(),
           (long long)b.date().time_since_epoch().count());
    printf("cmp=%d%d%d%d%d%d%d|", (int)(a == a), (int)(a != b), (int)(a < b), (int)(b > a),
           (int)(a <= b), (int)(b >= a), (int)((a <=> b) < 0));
    sys_time<seconds> s = a.date();
    printf("vs_sys=%d%d|", (int)(a == s), (int)(a < s + seconds(1)));
  }
  return 0;
}
