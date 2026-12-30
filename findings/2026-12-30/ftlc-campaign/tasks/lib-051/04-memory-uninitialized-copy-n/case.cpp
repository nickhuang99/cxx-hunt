#include <memory>
#include <iostream>
struct S { int v; S(int x) : v(x) {} };
int main() {
  alignas(S) unsigned char buf[3 * sizeof(S)];
  S* b = reinterpret_cast<S*>(buf);
  int a[3] = {1, 2, 3};
  int* end = std::uninitialized_copy_n(a, 3, reinterpret_cast<int*>(buf));
  std::cout << (end - reinterpret_cast<int*>(buf)) << " " << *(int*)buf << "\n";
  (void)b; (void)a;
  return (end == reinterpret_cast<int*>(buf) + 3) ? 0 : 1;
}
