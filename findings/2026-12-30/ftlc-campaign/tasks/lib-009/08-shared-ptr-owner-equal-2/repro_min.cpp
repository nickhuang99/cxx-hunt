// minimal repro
#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = std::make_shared<int>(1);
  std::owner_equal eq;
  printf("%d\n", (int)eq(p, q)); }
