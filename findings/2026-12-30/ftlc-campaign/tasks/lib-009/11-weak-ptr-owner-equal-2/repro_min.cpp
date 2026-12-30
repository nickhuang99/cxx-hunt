// minimal repro
#include <memory>
#include <cstdio>
int main(){ std::weak_ptr<int> w;
  printf("%d\n", (int)std::owner_equal{}(w, std::weak_ptr<int>{})); }
