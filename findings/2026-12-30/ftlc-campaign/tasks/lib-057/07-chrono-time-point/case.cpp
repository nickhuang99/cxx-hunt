#include <chrono>
#include <iostream>
int main() {
  std::chrono::seconds s(5);
  std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp(s);
  std::chrono::time_point<std::chrono::system_clock, std::chrono::seconds> tp2 = tp + std::chrono::seconds(3);
  auto d = tp2 - tp;
  std::cout << d.count() << " " << (tp < tp2) << "\n";
  return (d.count() == 3 && tp < tp2) ? 0 : 1;
}
