// P0145R3 Stricter expression evaluation order — C++17
// Reference: cppreference language/eval_order.html; ISO N4659 [expr.call] [expr.ass] [over.match.oper]
// Why: make a << b << c, a = b and f(a, b) deterministic instead of unspecified order.
#include <iostream>

struct Rec {
  int vals[3];
  int n;
  Rec() : n(0) {}
  Rec& operator<<(int v) {
    if (n < 3) vals[n++] = v;
    return *this;
  }
};

int seq = 0;
int a() { return ++seq; }
int b() { return ++seq * 10; }
int c() { return ++seq * 100; }

int main() {
  Rec r;
  r << a() << b() << c();   // C++17: overloaded operator<< obeys built-in left-to-right (a before b before c)
  std::cout << r.vals[0] << ' ' << r.vals[1] << ' ' << r.vals[2] << '\n';

  // Built-in assignment: right operand sequenced before left operand.
  int arr[2] = {7, 7};
  int i = 0;
  arr[i] = i++;             // RHS i++ yields 0 (i becomes 1), then LHS is arr[1]
  std::cout << arr[0] << ' ' << arr[1] << ' ' << i << '\n';
  return 0;
}
