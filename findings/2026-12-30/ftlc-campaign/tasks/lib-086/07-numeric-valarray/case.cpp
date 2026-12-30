// numeric/valarray — std::valarray arithmetic, size/sum/max/min, apply, slice (C++11 [valarray])
#include <valarray>
#include <cstdio>
int main(){
  std::valarray<int> a{1,2,3,4}, b{10,20,30,40};
  std::valarray<int> c=a+b, d=b-a, e=a*2;
  std::printf("c=%d,%d,%d sum=%d max=%d min=%d\n", c[0], c[1], c[2], c.sum(), c.max(), c.min());
  std::printf("d=%d e=%d sz=%zu\n", d[3], e[3], a.size());
  std::valarray<double> v={1.0,4.0,9.0}; std::valarray<double> s=std::sqrt(v);
  std::printf("sqrt=%g\n", s[2]);
  std::slice sl(0,2,2); std::valarray<int> sv=b[sl]; std::printf("slice=%d,%d\n", sv[0], sv[1]);
  return 0;
}
