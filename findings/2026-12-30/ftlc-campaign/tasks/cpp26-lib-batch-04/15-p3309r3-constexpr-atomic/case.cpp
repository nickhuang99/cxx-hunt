// P3309R3 constexpr std::atomic and std::atomic_ref (C++26)
#include <atomic>
#include <cstdio>
constexpr int f() {
  std::atomic<int> a{1};
  a.store(2);
  a.fetch_add(3);
  return a.load();
}
int main() {
  constexpr int r = f();
  std::printf("%d\n", r);
}
