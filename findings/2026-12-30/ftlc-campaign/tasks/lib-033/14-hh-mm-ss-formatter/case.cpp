// std::formatter<hh_mm_ss> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/hh_mm_ss/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  hh_mm_ss<seconds> h{seconds{3725}};
  std::cout << std::format("{}|{:%H:%M:%S}", h, h) << "\n";
  return 0; }
