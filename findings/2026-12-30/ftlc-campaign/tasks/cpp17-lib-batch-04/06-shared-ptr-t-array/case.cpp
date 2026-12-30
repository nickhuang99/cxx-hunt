// P0497R0 std::shared_ptr<T[]> (array support for shared_ptr; in C++17,
// make_shared<T[]> is NOT part of the standard -- that is P0674R1, C++20)
#include <memory>
#include <cstdio>
#include <string>
struct E { int a; std::string s; E() : a(11), s("built") {} };
int main(){
  std::shared_ptr<int[]> p(new int[4]{1,2,3,4});
  p[2] = 20;
  std::printf("arr %d %d %d\n", p[0], p[2], p[3]);
  std::printf("elem_size %zu\n", sizeof(p[0]));
  E* raw = new E[2];
  std::shared_ptr<E[]> q(raw);
  std::printf("E %d %s\n", q[1].a, q[0].s.c_str());
  // bounded array type
  std::shared_ptr<int[3]> b(new int[3]{7,8,9});
  std::printf("bound %d %zu\n", b[1], sizeof(b));
  // unique_ptr<int[]> conversion
  std::unique_ptr<int[]> u(new int[2]{5,6});
  std::shared_ptr<int[]> s(std::move(u));
  std::printf("from_unique %d %d\n", s[0], s[1]);
  return 0;
}
