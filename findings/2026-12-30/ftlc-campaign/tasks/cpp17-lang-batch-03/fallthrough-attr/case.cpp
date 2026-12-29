// P0188R1 [[fallthrough]] attribute — C++17
// Reference: cppreference language/attributes/fallthrough.html; ISO N4659 [dcl.attr.fallthrough]
// Why: make intentional switch fallthrough explicit instead of relying on /* fall through */ comments.
#include <iostream>

int classify(int n) {
  int r = 0;
  switch (n) {
    case 0:
      r += 1;
      [[fallthrough]];
    case 1:
      r += 10;
      break;
    case 2:
      r += 100;
      [[fallthrough]];
    case 3:
      r += 1000;
      break;
    default:
      r = -1;
  }
  return r;
}

int main() {
  // [[fallthrough]] must only be accepted in a position where fallthrough actually happens:
  // a well-formed case chain with and without it.
  std::cout << classify(0) << ' ' << classify(1) << ' ' << classify(2) << ' '
            << classify(3) << ' ' << classify(9) << '\n';
  return 0;
}
