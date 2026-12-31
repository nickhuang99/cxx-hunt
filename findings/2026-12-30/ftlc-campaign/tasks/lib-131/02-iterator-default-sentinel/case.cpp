#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; std::counted_iterator<int*> it{a,3};
  std::default_sentinel_t s = std::default_sentinel;
  std::printf("ne=%d eq=%d size=%zu\n", it != s, it == std::default_sentinel, sizeof(std::default_sentinel_t)); }
