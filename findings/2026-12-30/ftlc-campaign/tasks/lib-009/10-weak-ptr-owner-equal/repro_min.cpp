// minimal repro
#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(3); std::weak_ptr<int> w = p;
  printf("%d\n", (int)std::owner_equal{}(w, p)); }
