// minimal repro
#include <memory>
#include <cstdio>
int main(){ std::shared_ptr<int> p = std::make_shared<int>(1);
  std::weak_ptr<int> w = p;
  std::owner_hash h;
  printf("%d\n", (int)(h(w) == h(p))); }
