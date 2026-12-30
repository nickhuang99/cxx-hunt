#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = std::make_shared<int>(2);
  printf("%d\n", (int)(p.owner_before(p) == false) + (int)(p.owner_before(q) || q.owner_before(p))); }
