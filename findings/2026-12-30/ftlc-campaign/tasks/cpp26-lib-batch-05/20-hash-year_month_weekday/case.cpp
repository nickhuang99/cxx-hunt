#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::year_month_weekday> h;
  auto v1 = year{2026}/month{12}/weekday_indexed{weekday{3},1}; auto v2 = year{2026}/month{12}/weekday_indexed{weekday{3},1}; auto v3 = year{2024}/month{2}/weekday_indexed{weekday{4},5};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
