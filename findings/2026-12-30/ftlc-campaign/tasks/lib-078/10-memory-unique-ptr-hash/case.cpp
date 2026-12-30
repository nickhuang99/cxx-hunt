// memory/unique ptr/hash — std::hash<std::unique_ptr<T>> (C++11 [depr.util.smartptr.unique_ptr.hash] C++14; C++11 DR)
#include <memory>
#include <functional>
#include <cstdio>
int main(){
  std::unique_ptr<int> p(new int(5));
  std::hash<std::unique_ptr<int>> h;
  std::size_t v=h(p);
  std::printf("nonzero=%d same=%d empty=%zu\n", v!=0, v==h(p), h(std::unique_ptr<int>()));
  return 0;
}
