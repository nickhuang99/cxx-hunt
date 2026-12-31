#include <cstdlib>
#include <iostream>
int main() {
  char* end = 0;
  const char* xs = "1.5e1rest";
  float f = std::strtof(xs, &end);
  std::cout << f << " " << (end - xs) << "\n";
  return (f == 15.0f && end - xs == 5) ? 0 : 1;
}
