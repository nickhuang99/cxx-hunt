// N2235: constexpr (C++11)
// Why: C++11 allows functions/variables/constructors to be usable in constant
// expressions ([dcl.constexpr]) so that array bounds, template arguments and
// static_assert conditions can be computed by ordinary (inline) code.
#include <cstdio>
constexpr int sq(int x){ return x * x; }            // single-return constexpr function
constexpr int cube(int x){ return x * sq(x); }
struct P { int x, y; constexpr P(int a, int b) : x(a), y(b) {} constexpr int dot() const { return x * 3 + y; } };
constexpr P origin(0, 0);
static_assert(sq(5) == 25, "sq");
static_assert(cube(3) == 27, "cube");
static_assert(P(2, 5).dot() == 11, "literal type ctor");
enum { N = cube(4) };
int arr[N];
int main(){
  constexpr int k = sq(12);
  int grid[k];
  std::printf("%d %d %zu %zu %d\n", k, (int)(sizeof(arr)/sizeof(arr[0])), sizeof grid, sizeof arr, origin.dot());
  return 0;
}
