#include <vector>
#include <cstdio>
int main(){ std::vector<int> v; v.reserve(4); v.push_back(1); v.insert(v.end(), 2, 5); v.erase(v.begin());
  v.pop_back(); v.shrink_to_fit(); int* p = v.data();
  std::printf("n=%zu cap=%zu first=%d ptr=%d\n", v.size(), v.capacity(), v.front(), p==nullptr?0:1); }
