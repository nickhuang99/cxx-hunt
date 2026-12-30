// std::formatter<gps_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/gps_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  gps_seconds g = gps_clock::from_utc(utc_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", g, g) << "\n";
  return 0; }
