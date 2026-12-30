#include <memory>
#include <cstdio>
struct Fancy {
  int* p;
  int* operator->() const { return p; }
};
int main() {
  int x[3] = {1, 2, 3};
  int* p = std::to_address(x);
  int* q = std::to_address(&x[1]);
  Fancy f{&x[2]};
  int* r = std::to_address(f);
  int* n = std::to_address((int*)nullptr);
  printf("%d %d %d null=%d\n", *p, *q, *r, (int)(n == nullptr));
  return 0;
}
