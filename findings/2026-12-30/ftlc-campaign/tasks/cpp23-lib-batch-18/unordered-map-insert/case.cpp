// cpp23-lib-batch-18 / unordered_map::insert  [C++11 <unordered_map>]
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>
#include <cstdio>
int main() {
  std::unordered_map<int,int> m{{1,11},{2,22}};
  // 1-3) value overloads
  auto [it1, ok1] = m.insert({1, 99});           // duplicate: keeps old 11
  auto [it2, ok2] = m.insert({3, 33});           // new
  std::printf("ok1=%d val1=%d ok2=%d val2=%d\n", (int)ok1, it1->second, (int)ok2, it2->second);
  // 4-6) hint overloads
  auto it3 = m.insert(m.begin(), {4, 44});
  auto it4 = m.insert(m.begin(), {4, 55});       // duplicate key 4
  std::printf("hint1=%d hint_dup=%d\n", it3->second, it4->second);
  // 7) range
  std::vector<std::pair<int,int>> v{{2,222},{5,55},{2,202}};
  m.insert(v.begin(), v.end());
  // 8) initializer list
  m.insert({{6,66},{7,77}});
  std::printf("size=%zu val2=%d val6=%d val7=%d\n", m.size(), m.at(2), m.at(6), m.at(7));
  // 9-10) node handle: existing key -> node retained; new key -> inserted
  auto nh1 = m.extract(5);
  auto r1 = m.insert(std::move(nh1));
  auto nh2 = m.extract(5);
  nh2.key() = 50;
  auto r2 = m.insert(std::move(nh2));
  std::printf("r1_ins=%d r1_ret=%d r2_ins=%d nh2_empty=%d val50=%d\n",
    (int)r1.inserted, (int)(r1.position != m.end()), (int)r2.inserted,
    (int)r1.node.empty(), m.find(50)->second);
  std::vector<int> ks; for (auto& kv : m) ks.push_back(kv.first);
  std::sort(ks.begin(), ks.end());
  for (int k : ks) printf("%d:%d ", k, m[k]); printf("\n");
}
