#include <memory>
#include <cstdio>
int main(){ std::allocation_result<int*> r{nullptr, 4};
  printf("%zu %d\n", r.count, (int)(r.ptr == nullptr)); }
