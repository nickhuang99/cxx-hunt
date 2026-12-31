#include <chrono>
#include <cstdio>
int main(){
  auto a = std::chrono::steady_clock::now();
  auto b = std::chrono::steady_clock::now();
  std::printf("nondec=%d\n", (int)(b >= a));
}
