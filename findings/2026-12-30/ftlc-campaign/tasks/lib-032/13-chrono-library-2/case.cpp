// chrono library calendar — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono; using namespace std::chrono_literals;
  year_month_day d{year{2024}, February, day{29}}; year_month_day bad{year{2023}, February, day{29}};
  std::cout << (int)d.ok() << (int)bad.ok() << (int)year{2024}.is_leap() << (unsigned)weekday{sys_days{d}}.c_encoding() << "\n";
  return 0; }
