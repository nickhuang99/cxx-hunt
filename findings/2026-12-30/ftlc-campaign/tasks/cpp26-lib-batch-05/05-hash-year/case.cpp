#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<std::chrono::year> h;
  auto v1 = year{2026}; auto v2 = year{2026}; auto v3 = year{1984};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  (void)v3;
  std::printf("ok=%d\n", (int)v1.ok());
}
