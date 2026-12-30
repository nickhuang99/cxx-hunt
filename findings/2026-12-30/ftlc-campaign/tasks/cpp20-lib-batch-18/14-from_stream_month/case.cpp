// from_stream(month) (C++20, P0355R7) — ISO [time.cal.month.nonmembers]
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/month/from_stream.html
#include <chrono>
#include <cstdio>
#include <sstream>
using namespace std::chrono;
int main(){
  { month v{}; std::istringstream i("12"); auto& r = from_stream(i, "%m", v);
    printf("ok=%d,%d,%u,%d|", (int)(&r == &i), (int)i.fail(), (unsigned)v, (int)v.ok()); }
  { month v{}; std::istringstream i("June"); from_stream(i, "%B", v); printf("B=%d,%u|", (int)i.fail(), (unsigned)v); }
  { month v{}; std::istringstream i("Jun"); from_stream(i, "%b", v); printf("b=%d,%u|", (int)i.fail(), (unsigned)v); }
  { month v{}; std::istringstream i("December"); from_stream(i, "%B", v); printf("Dec=%d,%u|", (int)i.fail(), (unsigned)v); }
  // 边界：0 / 13 → failbit；名称非法 → failbit；失败不改目标
  { month v{7}; std::istringstream i("0"); from_stream(i, "%m", v); printf("m0=%d,%u|", (int)i.fail(), (unsigned)v); }
  { month v{7}; std::istringstream i("13"); from_stream(i, "%m", v); printf("m13=%d,%u|", (int)i.fail(), (unsigned)v); }
  { month v{7}; std::istringstream i("NotaMonth"); from_stream(i, "%b", v); printf("bad=%d,%u|", (int)i.fail(), (unsigned)v); }
  { month v{}; std::istringstream i("13"); from_stream(i, "%B", v); printf("B13=%d|", (int)i.fail()); }
  // 目标类型不能表示的多余字段
  { month v{7}; std::istringstream i("2024-03"); from_stream(i, "%Y-%m", v); printf("extra=%d,%u|", (int)i.fail(), (unsigned)v); }
  printf("\n");
  return 0;
}
