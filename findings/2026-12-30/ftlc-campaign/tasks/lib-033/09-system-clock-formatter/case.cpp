// std::formatter<sys_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/system_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  sys_seconds t{seconds{3600}};
  std::cout << std::format("{}|{:%F %T}", t, t) << "\n";
  return 0; }
