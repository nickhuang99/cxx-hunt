#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, even, odd;
  auto r = std::ranges::partition_copy(v, std::back_inserter(even), std::back_inserter(odd), [](int x){ return x%2==0; });
  std::printf("%zu %zu %d\n", even.size(), odd.size(), (int)(r.in == v.end())); }
