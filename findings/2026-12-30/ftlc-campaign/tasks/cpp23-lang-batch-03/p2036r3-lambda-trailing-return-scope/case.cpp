// P2036R3 / P2579R0 DR11: Change scope of lambda trailing-return-type
#include <cstdio>
int main() {
  // (a) init-capture visible in the trailing return type (P2036R3; DR to C++11)
  auto f = [n = 4](int y) -> decltype(n) { return n + y; };
  std::printf("%d\n", f(2));
  // (b) P2579R0: lambda capture scope in default argument / member access of trailing return type
  struct T {
    int m = 5;
    auto h() { return [k = m]() -> decltype(k) { return k + 1; }; }
  };
  T t;
  std::printf("%d\n", t.h()());
  // (c) name shadowing: the capture shadows the outer variable in the trailing return type
  int n = 100;
  auto g = [n = 1.5](int y) -> decltype(n) { return n + y; };  // decltype(n) == double (capture, not outer int)
  std::printf("%.1f\n", g(2));
  // (d) `this` is in scope in trailing return type with [x = this->m]
  auto q = [self = t]() -> decltype(self.m) { return self.m; };
  std::printf("%d\n", q());
}
