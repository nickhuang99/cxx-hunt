#include <linalg>
#include <mdspan>
#include <cstdio>
int main(){
  double a[3] = {1.0, 2.0, 3.0};
  double b[3] = {4.0, 5.0, 6.0};
  std::mdspan<double, std::extents<std::size_t, 3>> va(a), vb(b);
  std::printf("%.1f\n", std::linalg::dot(va, vb));
}
