#include <ranges>
#include <vector>
#include <cstdio>

// member empty() path
struct MemEmpty { bool empty() const { return true; } int* begin() const { return nullptr; } int* end() const { return nullptr; } };
// size() path: size()==0 decides
struct SzPath { unsigned long s = 0; unsigned long size() const { return s; } int* begin() const { return nullptr; } int* end() const { return nullptr; } };
// forward-iterator path: begin==end decides
struct IterPath { int* b = nullptr; int* e = nullptr; int* begin() const { return b; } int* end() const { return e; } };

int main() {
  int a[2] = {1, 2};
  int e[1] = {0};
  std::vector<int> v;
  std::vector<int> v2(3);
  MemEmpty me;
  SzPath sz0; SzPath sz5; sz5.s = 5;
  int x = 0;
  IterPath ip{&x, &x}, ip2{&x, &x + 1};
  std::printf("%d %d %d %d %d %d %d %d %d\n",
              (int)std::ranges::empty(a), (int)std::ranges::empty(e),
              (int)std::ranges::empty(v), (int)std::ranges::empty(v2),
              (int)std::ranges::empty(me),
              (int)std::ranges::empty(sz0), (int)std::ranges::empty(sz5),
              (int)std::ranges::empty(ip), (int)std::ranges::empty(ip2));
  return 0;
}
