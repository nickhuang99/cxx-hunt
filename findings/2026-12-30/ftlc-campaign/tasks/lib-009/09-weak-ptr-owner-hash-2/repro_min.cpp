// minimal repro
#include <memory>
#include <cstdio>
int main(){ std::weak_ptr<int> w;
  { auto p = std::make_shared<int>(2); w = p; }
  std::owner_hash h; printf("%d\n", (int)(h(w) == h(std::weak_ptr<int>{}))); }
