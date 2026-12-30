// C++17 overload (2): uninitialized_fill_n(ExecutionPolicy&&, first, count, value)
#include <memory>
#include <execution>
#include <cstdio>
int main() {
  void* raw = ::operator new(sizeof(int) * 3);
  int* p = static_cast<int*>(raw);
  std::uninitialized_fill_n(std::execution::seq, p, 3, 9);
  printf("%d %d %d\n", p[0], p[1], p[2]);
  ::operator delete(raw);
  return 0;
}
