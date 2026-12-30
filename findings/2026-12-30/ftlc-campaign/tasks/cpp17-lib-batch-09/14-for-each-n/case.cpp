// std::for_each_n (C++17, P0024R2, [alg.foreach])
// why: apply a function to the first n elements; returns the end iterator; n==0 is a no-op.
#include <algorithm>
#include <execution>
#include <vector>
#include <cstdio>
int main(){
  std::vector<int> v{5,4,3,2,1};
  auto r = std::for_each_n(std::execution::seq, v.begin(), 3, [](int& x){ x*=10; });
  printf("n3=%ld v=%d,%d,%d,%d,%d\n", (long)(r-v.begin()), v[0],v[1],v[2],v[3],v[4]);
  auto z = std::for_each_n(v.begin(), 0, [](int& x){ x=99; });
  printf("n0=%ld first=%d\n", (long)(z-v.begin()), v[0]);
  int acc = 0;
  std::for_each_n(v.cbegin(), 2, [&](int x){ acc += x; });
  printf("csum=%d\n", acc);
  return 0;
}
