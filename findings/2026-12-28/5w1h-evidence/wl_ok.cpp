#include <chrono>
#include <iostream>
int main(){ using namespace std::chrono;
  std::cout << weekday{Friday}.ok() << ' ' << weekday{7}.ok() << ' ' << weekday{8}.ok() << '\n';
  std::cout << weekday_last{Friday}.ok() << ' ' << weekday_last{weekday{8}}.ok() << '\n'; }
