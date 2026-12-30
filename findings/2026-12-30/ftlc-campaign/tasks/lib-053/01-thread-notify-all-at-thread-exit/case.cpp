#include <thread>
#include <atomic>
#include <iostream>
int main() {
  std::atomic<int> n(0);
  auto f = [&](int v){ struct S { std::atomic<int>* p; int v; ~S(){ p->fetch_add(v); } } s{&n, v}; (void)s; };
  std::thread a(f, 1), b(f, 2);
  a.join(); b.join();
  n += 0;
  std::cout << n.load() << "\n";
  return n.load() == 3 ? 0 : 1;
}
