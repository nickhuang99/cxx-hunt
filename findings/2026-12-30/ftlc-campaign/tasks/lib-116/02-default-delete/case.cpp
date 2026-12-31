#include <memory>
#include <cstdio>
int main(){ std::default_delete<int> d; int* p = new int(7); d(p);
  std::unique_ptr<int> u(new int(3)); std::printf("%d\n", *u); }
