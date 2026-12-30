// weekday operator+=/-= days — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/weekday/operator_arith_2.html
#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  weekday w{5}; w += days{3}; weekday w2 = w; w -= days{10};
  std::cout << (unsigned)w2.c_encoding() << "|" << (unsigned)w.c_encoding() << "|" << (unsigned)(w2 + days{1}).c_encoding() << "\n";
  return 0; }
