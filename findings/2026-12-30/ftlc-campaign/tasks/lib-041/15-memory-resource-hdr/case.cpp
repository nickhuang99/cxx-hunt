// header <memory_resource> (C++20) — /mnt/sda3/diabloforum/cpp-20250209/en/cpp/header/memory_resource.html
#include <memory_resource>
#include <cstdio>
int main(){
#ifdef __cpp_lib_memory_resource
  std::pmr::monotonic_buffer_resource r(1024); std::pmr::vector<int> v(&r); v.push_back(4);
  printf("%ld %d\n", (long)__cpp_lib_memory_resource, v[0]);
#else
  printf("undef\n");
#endif
  return 0; }
