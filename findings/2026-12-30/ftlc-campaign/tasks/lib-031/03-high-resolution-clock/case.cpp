// high_resolution_clock — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/high_resolution_clock.html
#include <chrono>
#include <iostream>
#include <type_traits>
int main(){ using namespace std::chrono;
  auto t = high_resolution_clock::now(); auto t2 = t + high_resolution_clock::duration{1};
  std::cout << (t2 > t) << "|" << std::chrono::is_clock_v<high_resolution_clock> << "|"
            << std::is_same<high_resolution_clock::period, std::ratio<1>>::value << "\n";
  return 0; }
