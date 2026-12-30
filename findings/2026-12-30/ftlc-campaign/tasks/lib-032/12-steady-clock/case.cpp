// steady_clock — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/steady_clock.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  auto t1 = steady_clock::now(); auto t2 = steady_clock::now();
  std::cout << (t2 >= t1) << "|" << steady_clock::is_steady << "|" << std::chrono::is_clock_v<steady_clock> << "\n";
  return 0; }
