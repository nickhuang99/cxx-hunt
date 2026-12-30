// cpp23-lib-batch-18 / unordered_multimap::insert_range  [P1206R7]
#include <unordered_map>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdio>
int main() {
  std::unordered_multimap<int,int> c{{1,11},{3,33},{2,22},{4,44}};
  const auto rg = {std::pair{-1,-11}, std::pair{3,-33}, std::pair{-2,-22}};
  c.insert_range(rg);
  std::printf("size=%zu count3=%zu count1=%zu\n", c.size(), c.count(3), c.count(1));
  // empty range + single-pass list range
  std::vector<std::pair<int,int>> empty;
  c.insert_range(empty);
  std::list<std::pair<int,int>> l{{5,55},{1,12}};
  c.insert_range(l);
  std::printf("size2=%zu count5=%zu count1_2=%zu\n", c.size(), c.count(5), c.count(1));
  std::vector<int> k, v;
  for (auto& kv : c) { k.push_back(kv.first); v.push_back(kv.second); }
  std::sort(k.begin(), k.end()); std::sort(v.begin(), v.end());
  for (int x : k) printf("%d ", x); printf("\n");
  for (int x : v) printf("%d ", x); printf("\n");
}
