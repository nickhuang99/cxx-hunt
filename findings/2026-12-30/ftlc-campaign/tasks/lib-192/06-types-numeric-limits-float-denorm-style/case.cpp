#include <limits>
#include <iostream>
int main() {
  std::float_denorm_style s = std::numeric_limits<float>::has_denorm;
  std::cout << (s == std::denorm_present || s == std::denorm_absent || s == std::denorm_indeterminate) << "\n";
  return (s != std::denorm_indeterminate) ? 0 : 1;
}
