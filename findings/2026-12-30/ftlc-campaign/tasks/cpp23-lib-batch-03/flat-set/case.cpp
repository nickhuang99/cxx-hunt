// P1222R4 <flat_set>: std::flat_set / flat_multiset — sorted contiguous container adaptor.
#include <flat_set>
#include <vector>
#include <string>
#include <cstdio>
#include <utility>
int main(){
  std::flat_set<int> s{3,1,2,2,1};
  s.insert(0); s.insert(4);
  printf("size=%zu contains2=%d contains9=%d\n", s.size(), (int)s.contains(2), (int)s.contains(9));
  for(int x: s) printf("%d ", x); printf("\n");
  auto v = std::move(s).extract(); // container_type: std::vector<int>, sorted
  printf("extract_sorted=%d size=%zu\n", (int)(v == std::vector<int>{0,1,2,3,4}), v.size());
  std::flat_multiset<int> ms{5,1,5};
  ms.insert(5);
  printf("ms_size=%zu count5=%zu\n", ms.size(), ms.count(5));
  return 0;
}
