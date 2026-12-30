#include <chrono>
#include <functional>
#include <cstdio>
int main(){
  using namespace std::chrono;
  std::hash<duration<long,std::milli>> h;
  auto v1 = duration<long,std::milli>{2500}; auto v2 = duration<long,std::milli>{2500};
  auto v3 = duration<long,std::milli>{7};
  std::printf("eq=%d noexcept=%d\n", (int)(h(v1)==h(v2)), (int)noexcept(h(v1)));
  std::printf("v=%lld\n", (long long)v3.count());
}
