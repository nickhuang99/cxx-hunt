// std::formatter<utc_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/utc_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  utc_seconds u = utc_clock::from_sys(sys_seconds{seconds{7200}});
  std::cout << std::format("{}|{:%F %T}", u, u) << "\n";
  return 0; }
