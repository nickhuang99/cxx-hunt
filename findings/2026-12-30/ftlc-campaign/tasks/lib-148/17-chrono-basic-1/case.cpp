#include <chrono>
#include <cstdio>
int main(){
  std::chrono::seconds s(2);
  std::chrono::milliseconds ms = s;
  auto t = std::chrono::duration_cast<std::chrono::seconds>(std::chrono::milliseconds(2500));
  std::printf("%lld %lld\n", (long long)ms.count(), (long long)t.count());
}
