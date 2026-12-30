// chrono library (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono; using namespace std::chrono_literals;
  auto d = 2024y/March/15d; auto tp = sys_days{d} + 12h + 30min;
  std::cout << (int)d.year() << "|" << (unsigned)d.month() << "|" << (unsigned)d.day() << "|"
            << duration_cast<minutes>(tp.time_since_epoch()).count() << "\n";
  return 0; }
