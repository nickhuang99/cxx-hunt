#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::month_weekday> h;
  auto v1 = month{11}/weekday_indexed{weekday{4},2}; auto v2 = month{11}/weekday_indexed{weekday{4},2}; auto v3 = month{3}/weekday_indexed{weekday{1},1};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
