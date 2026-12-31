#include <cfloat>
#include <limits>
#include <iostream>
int main() {
  std::cout << (std::numeric_limits<float>::is_iec559 == std::numeric_limits<double>::is_iec559)
            << " " << (std::numeric_limits<float>::radix == 2) << "\n";
  return (std::numeric_limits<float>::radix == 2) ? 0 : 1;
}
