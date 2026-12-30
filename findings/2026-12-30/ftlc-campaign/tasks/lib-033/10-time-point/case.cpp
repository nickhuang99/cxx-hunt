// time_point — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_point.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  time_point<system_clock, seconds> tp{seconds{90}};
  auto tp2 = time_point_cast<milliseconds>(tp);
  std::cout << tp.time_since_epoch().count() << "|" << tp2.time_since_epoch().count() << "|"
            << (tp2 > tp) << "|" << (tp2 - tp).count() << "\n";
  return 0; }
