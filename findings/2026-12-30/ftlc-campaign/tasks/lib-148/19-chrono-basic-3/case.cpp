#include <chrono>
#include <cstdio>
int main(){
  auto d = std::chrono::seconds(1) + std::chrono::milliseconds(500);
  std::printf("%lld ms=%d\n", (long long)std::chrono::duration_cast<std::chrono::milliseconds>(d).count(),
              (int)std::chrono::duration<long long, std::milli>::period::den);
}
