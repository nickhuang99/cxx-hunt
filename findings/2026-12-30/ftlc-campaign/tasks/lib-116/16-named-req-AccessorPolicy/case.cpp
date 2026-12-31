#include <mdspan>
#include <cstdio>
int main(){ int data[4]{0,1,2,3};
  using A = std::default_accessor<int>;
  using M = std::mdspan<int, std::dextents<int,1>, std::layout_right, A>;
  M m(data, 4); A acc;
  std::printf("%d %d %d\n", m[1], m[3], acc.access(data, 2)); }
