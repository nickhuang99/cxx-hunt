// cpp23-lib-batch-18 / unordered_set::insert  [C++11 <unordered_set>]
#include <unordered_set>
#include <vector>
#include <algorithm>
#include <cstdio>
int main() {
  std::unordered_set<int> s{1, 2};
  auto [it1, ok1] = s.insert(1);          // duplicate
  auto [it2, ok2] = s.insert(3);          // new
  std::printf("ok1=%d v1=%d ok2=%d v2=%d\n", (int)ok1, *it1, (int)ok2, *it2);
  auto it3 = s.insert(s.begin(), 4);      // hint
  auto it4 = s.insert(s.begin(), 4);      // hint, dup
  std::printf("hint=%d,%d\n", *it3, *it4);
  std::vector<int> v{2, 5, 5, 6};         // range with duplicates
  s.insert(v.begin(), v.end());
  s.insert({7, 8});                       // initializer list
  std::printf("size=%zu has5=%zu has6=%zu has7=%zu has8=%zu\n", s.size(), s.count(5), s.count(6), s.count(7), s.count(8));
  // node handle
  auto nh1 = s.extract(5);
  auto r1 = s.insert(std::move(nh1));     // 5 now free -> inserted
  auto nh2 = s.extract(5);
  std::unordered_set<int> other{5};
  auto r2 = other.insert(std::move(nh2)); // duplicate in other -> node retained
  std::printf("r1_ins=%d nh1_empty=%d r2_ins=%d other_size=%zu r2_has5=%zu\n",
    (int)r1.inserted, (int)nh2.empty(), (int)r2.inserted, other.size(), r2.position != other.end() ? *r2.position : -1);
  std::vector<int> out(s.begin(), s.end());
  std::sort(out.begin(), out.end());
  for (int x : out) printf("%d ", x); printf("\n");
}
