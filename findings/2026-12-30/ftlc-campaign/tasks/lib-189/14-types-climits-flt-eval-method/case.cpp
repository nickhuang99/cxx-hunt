#include <cfloat>
#include <iostream>
int main() {
  int m = FLT_EVAL_METHOD;
  std::cout << m << "\n";
  return (m >= -1 && m <= 2) ? 0 : 1;
}
