// minimal repro
#include <memory>
#include <cstdio>
int main(){ std::shared_ptr<int> p = std::make_shared<int>(1);
  std::owner_hash h; std::owner_equal e;
  printf("%d\n", (int)(h(p) == h(p)) + (int)e(p, p)); }
