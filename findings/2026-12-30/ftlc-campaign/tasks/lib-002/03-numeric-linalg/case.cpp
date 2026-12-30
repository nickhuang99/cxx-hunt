#include <linalg>
#include <vector>
#include <cstdio>
int main(){ std::vector<float> a{1,2,3}, b{4,5,6};
  std::linalg::vector_norm2(std::linalg::in_vec, a);
  printf("ok\n"); }
