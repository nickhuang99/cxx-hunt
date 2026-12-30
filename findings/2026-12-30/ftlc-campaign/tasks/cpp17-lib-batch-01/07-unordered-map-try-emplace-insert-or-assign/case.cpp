// N4279 — std::unordered_map::try_emplace / insert_or_assign.
#include <cstdio>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

struct Val {
  int a;
  std::unique_ptr<int> p;
  Val(int a_, int p_) : a(a_), p(new int(p_)) {}
  Val(const Val&) = delete;
  Val& operator=(const Val&) = delete;
  Val(Val&&) = default;
  Val& operator=(Val&&) = default;
};

int main() {
  std::unordered_map<std::string, Val> m;
  auto r1 = m.try_emplace("a", 1, 10);
  auto r2 = m.try_emplace("a", 2, 20);  // no construction
  std::string k = "b";
  m.try_emplace(k, 3, 30);
  bool key_intact = (k == "b");

  std::unordered_map<std::string, int> mi;
  auto i1 = mi.insert_or_assign("x", 1);
  auto i2 = mi.insert_or_assign("x", 2);
  auto i3 = mi.insert_or_assign("y", 3);

  std::unordered_map<std::string, Val> m2;
  auto s1 = m2.insert_or_assign("k", Val(7, 70));
  auto s2 = m2.insert_or_assign("k", Val(8, 80));
  auto s3 = m2.insert_or_assign("n", Val(9, 90));

  auto h2 = mi.insert_or_assign(mi.end(), "z", 26);
  auto h1 = m.try_emplace(m.end(), "c", 4, 40);

  // rehash does not break the returned iterators' key/value
  m.reserve(64);
  std::printf("r1=%d r2=%d a=%d p=%d key=%d ins=%d/%d size=%zu it3=%s/%d h1=%d h2=%d val2=%d/%d\n",
              r1.second, r2.second, r2.first->second.a, *r2.first->second.p, (int)key_intact,
              (int)i1.second, (int)i2.second, mi.size(), i3.first->first.c_str(), i3.first->second,
              h1->second.a, (int)h2->second, s2.first->second.a, *s2.first->second.p);
  std::printf("x=%d y=%d z=%d k=%d n=%d s3=%d/%d\n",
              mi["x"], mi["y"], mi["z"], s2.first->second.a, s3.first->second.a,
              s1.second, s3.second);
  return 0;
}
