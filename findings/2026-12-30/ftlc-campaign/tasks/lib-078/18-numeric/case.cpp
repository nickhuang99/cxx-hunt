// numeric — the numerics library in C++11: <numeric> accumulate/partial_sum/inner_product/iota + <cmath>/<complex>/<valarray>
#include <numeric>
#include <vector>
#include <cstdio>
#include <complex>
int main(){
  std::vector<int> v{1,2,3,4};
  int s=std::accumulate(v.begin(), v.end(), 0);
  int ip=std::inner_product(v.begin(), v.end(), v.begin(), 0);
  std::vector<int> p(4); std::partial_sum(v.begin(), v.end(), p.begin());
  std::iota(v.begin(), v.end(), 10);
  std::printf("sum=%d ip=%d p3=%d iota=%d\n", s, ip, p[3], v[3]);
  std::complex<double> z(1,2);
  std::printf("cabs=%d\n", (int)(std::abs(z)>2.2));
  return 0;
}
