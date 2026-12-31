#include <numeric>
#include <vector>
#include <cstdio>
int main() {
  std::vector<int> v(5);
  std::iota(v.begin(), v.end(), -2);
  printf("%d %d %d\n", v.front(), v.back(), (int)v.size());
  int a[4] = {};
  std::iota(a, a + 4, 10);          // returns void
  printf("%d %d %d\n", a[0], a[3], (int)(sizeof(a)/sizeof(a[0])));
  // value type different from element type (long long start into int array)
  long long big[3] = {};
  std::iota(big, big + 3, 1000000000000LL);
  printf("%lld %lld\n", big[0], big[2]);
}
