// from_stream(day) (C++20, P0355R7) — ISO [time.cal.day.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/day/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { day v{}; std::istringstream i("15"); auto& r = from_stream(i, "%d", v);
    printf("ok=%d,%d,%u,%d|", (int)(&r == &i), (int)i.fail(), (unsigned)v, (int)v.ok()); }
  { day v{}; std::istringstream i("31"); from_stream(i, "%d", v); printf("d31=%d,%d|", (int)i.fail(), (int)v.ok()); }
  { day v{}; std::istringstream i("5"); from_stream(i, "%e", v); printf("e=%d,%u|", (int)i.fail(), (unsigned)v); }
  // 边界：0 / 32 非法；失败不改目标
  { day v{9}; std::istringstream i("0"); from_stream(i, "%d", v); printf("d0=%d,%u|", (int)i.fail(), (unsigned)v); }
  { day v{9}; std::istringstream i("32"); from_stream(i, "%d", v); printf("d32=%d,%u|", (int)i.fail(), (unsigned)v); }
  { day v{9}; std::istringstream i("xx"); from_stream(i, "%d", v); printf("bad=%d,%u|", (int)i.fail(), (unsigned)v); }
  // %d 两位宽度（"15x" 应留 'x' 不消费）
  { day v{}; std::istringstream i("15x"); from_stream(i, "%d", v); printf("left=%d,%u,%d|", (int)i.fail(), (unsigned)v, (int)i.peek()); }
  // 目标类型不能表示的字段
  { day v{9}; std::istringstream i("2024-03-05"); from_stream(i, "%F", v); printf("extra=%d,%u|", (int)i.fail(), (unsigned)v); }
  printf("\n");
  return 0;
}
