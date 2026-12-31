#include <cfloat>
#include <iostream>
int main() {
  int r = FLT_ROUNDS;
  std::cout << r << "\n";
  return (r >= -1 && r <= 3) ? 0 : 1;
}
