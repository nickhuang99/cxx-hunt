#include <queue>
#include <cstdio>
struct U { int v; };   // no operator==
int main() {
  // queue<int>::operator== compares elements with ==; a key without == must be rejected
  std::queue<U> a, b;
  U u{1}; a.push(u); b.push(u);
  bool r = (a == b);
  (void)r;
  return 0;
}
