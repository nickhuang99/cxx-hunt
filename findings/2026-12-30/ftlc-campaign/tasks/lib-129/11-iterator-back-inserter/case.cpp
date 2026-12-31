#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto bi = std::back_inserter(v);
  *bi = 3; ++bi; *bi = 4; std::list<int> l; auto bl = std::back_inserter(l);
  bl = 9; std::printf("v=%zu last=%d l=%zu\n", v.size(), v.back(), l.size()); }
