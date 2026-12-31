#include <memory>
#include <cstdio>
int main(){ std::allocation_result<int*> r{nullptr, 8};
  std::printf("%d %zu\n", (int)(r.ptr==nullptr), r.count); }
