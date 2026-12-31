#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3};
  auto it = v.begin();
  std::printf("contig=%d off=%ld\n", (int)(&*it == v.data()), (long)(&*(it+2) - v.data())); }
