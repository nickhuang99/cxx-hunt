// C++ named requirement: TrivialClock (C++11) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/named_req/TrivialClock.html
#include <chrono>
#include <cstdio>
int main(){ auto t1 = std::chrono::steady_clock::now(); auto t2 = std::chrono::steady_clock::now();
  printf("%d %d\n", (int)std::chrono::steady_clock::is_steady, (int)(t2 >= t1)); return 0; }
