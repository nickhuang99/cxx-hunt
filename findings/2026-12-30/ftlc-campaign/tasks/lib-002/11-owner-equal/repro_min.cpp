// minimal repro
#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = p, r = std::make_shared<int>(1);
  std::owner_equal eq;
  printf("%d %d\n", (int)eq(p, q), (int)eq(p, r)); }
