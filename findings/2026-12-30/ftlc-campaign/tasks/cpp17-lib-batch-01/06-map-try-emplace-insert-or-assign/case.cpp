// N4279 — std::map::try_emplace / insert_or_assign. Non-constructing lookup, move-only mapped type, key not moved.
#include <cstdio>
#include <map>
#include <memory>
#include <string>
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
  std::map<std::string, Val> m;
  auto r1 = m.try_emplace("a", 1, 10);
  auto r2 = m.try_emplace("a", 2, 20);  // must NOT construct nor move args
  bool ok1 = r1.second, ok2 = r2.second;
  int a_after = r2.first->second.a;
  int p_after = *r2.first->second.p;

  // key lvalue is NOT moved by try_emplace
  std::string k = "b";
  m.try_emplace(k, 3, 30);
  bool key_intact = (k == "b");

  // insert_or_assign: inserts new, assigns existing, returns pair<iterator,bool>
  std::map<std::string, int> mi;
  auto i1 = mi.insert_or_assign("x", 1);
  auto i2 = mi.insert_or_assign("x", 2);
  auto i3 = mi.insert_or_assign("y", 3);
  bool ins3 = i3.second;

  // move-only mapped type in insert_or_assign
  std::map<std::string, Val> m2;
  auto s1 = m2.insert_or_assign("k", Val(7, 70));
  auto s2 = m2.insert_or_assign("k", Val(8, 80));
  auto s3 = m2.insert_or_assign("n", Val(9, 90));

  // hint overloads return an iterator (not pair)
  auto h1 = m.try_emplace(m.end(), "c", 4, 40);
  auto h2 = mi.insert_or_assign(mi.end(), "z", 26);

  std::printf("r1=%d ok2=%d a=%d p=%d key=%d ins=%d/%d size=%zu it3=%s/%d h1=%d h2=%d val=%d/%d,%d\n",
              ok1, ok2, a_after, p_after, (int)key_intact,
              i1.second, i2.second, mi.size(), i3.first->first.c_str(), i3.first->second,
              h1->second.a, h2->second == 26 ? 1 : 0,
              s1.second, s2.second, (int)s2.first->second.a);
  std::printf("assigned x=%d y=%d z=%d k=%d/%d n=%d/%d\n",
              mi["x"], mi["y"], mi["z"],
              s2.first->second.a, *s2.first->second.p,
              s3.first->second.a, *s3.first->second.p);
  return 0;
}
