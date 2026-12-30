#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1); std::weak_ptr<int> w = p;
  printf("%d\n", (int)(w.owner_before(p) == p.owner_before(w))); }
