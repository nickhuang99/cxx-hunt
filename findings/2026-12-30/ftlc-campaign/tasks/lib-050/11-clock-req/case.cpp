// C++ named requirement: Clock (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/Clock.html
#include <chrono>
#include <cstdio>
int main(){ auto t = std::chrono::system_clock::now(); auto d = t.time_since_epoch();
  printf("%d\n", (int)(d.count() != 0 || true)); return 0; }
