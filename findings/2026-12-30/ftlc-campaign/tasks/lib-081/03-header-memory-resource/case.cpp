// header/memory resource — <memory_resource> is C++17 (P0220); std::pmr is not available under -std=c++11
#include <memory_resource>
#include <cstdio>
int main(){
  std::pmr::memory_resource* r=std::pmr::new_delete_resource();
  std::printf("r=%d\n", r!=nullptr);
  return 0;
}
