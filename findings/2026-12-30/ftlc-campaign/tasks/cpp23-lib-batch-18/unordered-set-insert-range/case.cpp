// cpp23-lib-batch-18 / unordered_set::insert_range  [P1206R7]
#include <unordered_set>
#include <vector>
#include <list>
#include <algorithm>
#include <cstdio>
int main() {
  std::unordered_set<int> s{1, 3, 2, 4};
  const auto rg = {-1, 3, -2};
  s.insert_range(rg);                       // 3 is duplicate -> ignored
  std::printf("size=%zu has3=%zu hasm2=%zu\n", s.size(), s.count(3), s.count(-2));
  std::vector<int> v{2, 10, 10, 11};        // duplicates inside the range
  s.insert_range(v);
  std::list<int> empty;
  s.insert_range(empty);
  std::printf("size2=%zu has10=%zu has11=%zu has1=%zu\n", s.size(), s.count(10), s.count(11), s.count(1));
  std::vector<int> out(s.begin(), s.end());
  std::sort(out.begin(), out.end());
  for (int x : out) printf("%d ", x); printf("\n");
  // insert_range on a fresh set
  std::unordered_set<int> fresh;
  fresh.insert_range(v);
  std::printf("fresh=%zu\n", fresh.size());
}
