// memory/shared ptr/hash — std::hash<std::shared_ptr<T>> (C++11 [util.smartptr.hash])
#include <memory>
#include <functional>
#include <cstdio>
int main(){
  auto p=std::make_shared<int>(5); auto q=p;
  std::hash<std::shared_ptr<int>> h;
  std::printf("same=%d nonzero=%d\n", h(p)==h(q), h(p)!=0);
  auto r=std::make_shared<int>(5);
  std::printf("sizeof=%zu ok=%d\n", sizeof(h), (int)(h(p)!=h(std::shared_ptr<int>())));
  return 0;
}
