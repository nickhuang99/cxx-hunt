// year operator cmp — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/year/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  year y1{2024}, y2{2024}, y3{2025};
  std::cout << (y1 == y2) << (y1 != y3) << "|" << (y1 <=> y3 < 0) << (y3 <=> y1 > 0) << "\n";
  return 0; }
