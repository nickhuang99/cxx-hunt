// std::formatter<duration> — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/duration/formatter.html
#include <chrono>
#include <format>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << std::format("{}|{:%Q %q}|{}", seconds{42}, milliseconds{1500}, hours{2}) << "\n";
  return 0; }
