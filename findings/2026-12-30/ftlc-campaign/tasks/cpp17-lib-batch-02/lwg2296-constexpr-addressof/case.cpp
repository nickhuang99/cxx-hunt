// LWG2296 — constexpr std::addressof (C++17)
// ISO: [specialized.addressof]; cppreference memory/addressof.html
#include <memory>
#include <cstdio>
struct S { int m; };
struct FakeAddr { int v; FakeAddr* operator&() const { return nullptr; } };
constexpr S global_s{7};
int main(){
  int x = 3;
  std::printf("addr=%d\n", (int)(std::addressof(x) == &x));
  FakeAddr f{5};
  FakeAddr* real = std::addressof(f);
  std::printf("fake=%d real_ok=%d\n", (int)((&f) == nullptr), (int)(real == reinterpret_cast<FakeAddr*>(&f)));
  constexpr const S* p = std::addressof(global_s);
  static_assert(p == &global_s, "");
  constexpr int y = 4;
  static_assert(std::addressof(y) == &y, "");
  static_assert(std::addressof(global_s)->m == 7, "");
  const int cx = 9;
  std::printf("cx=%d\n", (int)(std::addressof(cx) == &cx));
  return 0;
}
