// std::formatter<file_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/file_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  file_clock::time_point f = file_clock::from_sys(sys_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", f, f) << "\n";
  return 0; }
