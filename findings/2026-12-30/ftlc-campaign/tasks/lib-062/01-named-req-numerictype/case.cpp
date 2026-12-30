#include <type_traits>
#include <numeric>
#include <iostream>
// named requirement NumericType: supports arithmetic; check addable/multipliable
template<class T> T sum(T a, T b) { return a + b; }
int main() {
  std::cout << sum(1, 2) << " " << sum(1.5, 2.5) << "\n";
  return (sum(1, 2) == 3) ? 0 : 1;
}
