// deduction guides for std::packaged_task (C++17) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/thread/packaged_task/deduction_guides.html
#include <future>
#include <type_traits>
#include <cstdio>
struct Add { int operator()(int a) const { return a + 1; } };
int main(){ std::packaged_task<int()> t1([]{ return 1; });
  auto f1 = t1.get_future(); t1(); int v1 = f1.get();
  auto t2 = std::packaged_task(Add{}); auto f2 = t2.get_future(); t2(4);
  bool same = std::is_same<decltype(t2), std::packaged_task<int(int)>>::value;
  printf("%d %d %d\n", v1, f2.get(), (int)same); return 0; }
