// time_zone operator cmp (UTC/Etc/UTC alias) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_zone/operator_cmp.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  const time_zone* a = locate_zone("UTC"); const time_zone* b = locate_zone("UTC");
  const time_zone* c = locate_zone("Etc/UTC");
  std::cout << (*a == *b) << (*a != *c) << (*a == *c) << "\n";
  return 0; }
