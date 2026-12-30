#include <iterator>
#include <cstdio>
int main(){ int a[]={1,2,3}; using CI = std::counted_iterator<int*>;
  CI it1{a,3}, it0{a,0};
  std::printf("ne=%d eq=%d rev=%d\n", it1!=std::default_sentinel, it0==std::default_sentinel, std::default_sentinel==it0); }
