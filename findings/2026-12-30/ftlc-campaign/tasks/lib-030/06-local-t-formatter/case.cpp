// std::formatter<local_time> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/local_t/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  local_seconds lt{seconds{3725}};
  std::cout << std::format("{}|{:%F %T}", lt, lt) << "\n";
  return 0; }
