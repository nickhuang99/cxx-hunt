// N3668 std::exchange (C++14): replaces obj with new value, returns the old value.
#include <cstdio>
#include <memory>
#include <utility>
#include <vector>

struct S { int a; int b; };
struct F { int v; explicit F(int x) : v(x) {} };

int main() {
  int x = 5;
  int old_x = std::exchange(x, 10);
  std::printf("old=%d new=%d\n", old_x, x);

  // chain: exchange returns the previous value
  int a = 1, b = 2;
  int r = std::exchange(a, std::exchange(b, 3));
  std::printf("a=%d b=%d r=%d\n", a, b, r);

  // aggregate struct (move assignment through exchange)
  S s{1, 2};
  S os = std::exchange(s, S{7, 8});
  std::printf("s=%d,%d os=%d,%d\n", s.a, s.b, os.a, os.b);

  // vector element
  std::vector<int> v{1, 2, 3};
  int ov = std::exchange(v[1], 9);
  std::printf("ov=%d v1=%d\n", ov, v[1]);

  // unique_ptr: old pointer handed back, source becomes null
  std::unique_ptr<int> p(new int(42));
  std::unique_ptr<int> op = std::exchange(p, nullptr);
  std::printf("old=%d newnull=%d\n", *op, (int)(p == nullptr));

  // converting assignment: F(int) temporary assigned into F
  F f(1);
  F of = std::exchange(f, F(2));
  std::printf("f=%d of=%d\n", f.v, of.v);

  // self-exchange is allowed for a value that is copyable
  int y = 7;
  int oy = std::exchange(y, y);
  std::printf("oy=%d y=%d\n", oy, y);
  return 0;
}
