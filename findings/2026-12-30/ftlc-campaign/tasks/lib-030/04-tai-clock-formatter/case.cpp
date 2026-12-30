// std::formatter<tai_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/tai_clock/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  tai_seconds t = tai_clock::from_utc(utc_seconds{seconds{3600}});
  std::cout << std::format("{}|{:%F %T}", t, t) << "\n";
  return 0; }
