#include <string>
#include <iostream>
int main() {
  std::size_t pos = 0;
  float f = std::stof("3.5abc", &pos);
  std::cout << f << " " << pos << "\n";
  return (f == 3.5f && pos == 3) ? 0 : 1;
}
