#include <chrono>
#include <iostream>
int main() {
  std::chrono::seconds s(90);
  std::chrono::milliseconds ms = s;
  std::cout << ms.count() << " " << std::chrono::duration_cast<std::chrono::seconds>(ms).count() << "\n";
  return (ms.count() == 90000) ? 0 : 1;
}
