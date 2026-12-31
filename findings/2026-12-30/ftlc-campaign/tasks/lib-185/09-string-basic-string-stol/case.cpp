#include <string>
#include <iostream>
int main() {
  std::size_t pos = 0;
  long v = std::stol("123456789012", &pos);
  std::cout << v << " " << pos << "\n";
  return (v == 123456789012L && pos == 12) ? 0 : 1;
}
