// P0074R0 — make std::owner_less more transparent (std::owner_less<void>)
// ISO: [util.smartptr.ownerless]; cppreference memory/owner_less_void.html
#include <memory>
#include <set>
#include <cstdio>
#include <type_traits>
int main(){
  auto p = std::make_shared<int>(1), q = std::make_shared<int>(2);
  std::weak_ptr<int> w = p;
  std::owner_less<> ol;
  std::printf("transparent=%d\n", (int)std::is_same<std::owner_less<void>::is_transparent, void>::value);
  std::printf("lt=%d %d %d\n", (int)ol(p, q), (int)ol(q, p), (int)ol(p, p));
  std::printf("weak=%d %d %d\n", (int)ol(w, q), (int)ol(q, w), (int)ol(w, p));
  std::printf("empty=%d %d\n", (int)ol(std::shared_ptr<int>{}, p), (int)ol(std::shared_ptr<int>{}, std::shared_ptr<int>{}));
  std::set<std::shared_ptr<int>, std::owner_less<>> s;
  s.insert(p); s.insert(q); s.insert(p);
  std::printf("setsize=%d\n", (int)s.size());
  std::owner_less<std::shared_ptr<int>> ol2;
  std::printf("typed=%d\n", (int)ol2(p, q));
  // owner_less<> must accept shared_ptr<void> vs shared_ptr<int> (different static types)
  std::shared_ptr<void> vp = p;
  std::printf("diff=%d\n", (int)ol(vp, q));
  return 0;
}
