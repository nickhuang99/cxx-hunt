#include <unordered_map>
#include <unordered_set>
#include <memory>
#include <cstdio>
int main(){
  std::unordered_map<std::weak_ptr<int>, int> m;
  auto p = std::make_shared<int>(1);
  auto q = std::make_shared<int>(2);
  std::hash<std::weak_ptr<int>> h;
  std::printf("hash_eq=%d\n", (int)(h(p) == h(p)));
  m.emplace(p, 10);
  std::printf("find=%d size=%d\n", m.find(p)->second, (int)m.size());
  (void)q;
}
