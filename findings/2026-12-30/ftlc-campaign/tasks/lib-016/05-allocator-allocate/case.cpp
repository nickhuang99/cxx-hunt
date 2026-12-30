#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  int* p = a.allocate(5);
  p[0] = 1; p[4] = 5;
  printf("%d %d\n", p[0], p[4]);
  a.deallocate(p, 5);
  std::allocator<double> d;
  double* q = d.allocate(2);
  q[0] = 1.5; q[1] = 2.5;
  printf("%.1f\n", q[0] + q[1]);
  d.deallocate(q, 2);
}
