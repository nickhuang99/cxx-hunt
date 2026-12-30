// N3657 — Heterogeneous associative lookup (C++14): associative containers with a transparent
// comparator (std::less<>) support find/count/lower_bound etc. with a different key type
// without constructing a temporary key.
#include <cstdio>
#include <map>
#include <set>
#include <string>

struct Cnt {
  static int ctors;
  std::string s;
  Cnt(const char* p) : s(p) { ++ctors; }
  Cnt(const std::string& v) : s(v) { ++ctors; }
};

int Cnt::ctors = 0;

int main() {
  std::set<std::string, std::less<>> s;
  s.insert("alpha");
  s.insert("beta");
  s.insert("gamma");

  // heterogeneous key: const char* passed directly, no std::string temporary needed
  auto f1 = s.find("beta");
  auto f2 = s.find("delta");
  size_t c1 = s.count("alpha");
  auto lb = s.lower_bound("b");
  auto ub = s.upper_bound("b");

  std::map<std::string, int, std::less<>> m;
  m.emplace("one", 1);
  m.emplace("two", 2);
  m.emplace("three", 3);
  auto mf = m.find("two");
  auto mlb = m.lower_bound("o");  // first key >= "o" -> "one"
  auto mub = m.upper_bound("one");  // first key > "one" -> "three"
  bool eq_range = (m.equal_range("two").first->second == 2);

  // heterogeneous count on map, and insertion through operator[] with const char* builds a key
  size_t mc = m.count("three");

  // multi-word string_view-like / pointer with different cv? here: std::string vs const char*
  std::string key = "gamma";
  auto sf = s.find(key);

  std::printf("f1=%d f2=%d c1=%zu lb=%s ub=%s mf=%d m=%d/%d eq=%d mc=%zu sf=%d\n", (int)(f1 != s.end()),
              (int)(f2 != s.end()), c1, lb->c_str(), ub->c_str(), (mf != m.end()),
              mlb->second, mub->second, (int)eq_range, mc, (int)(sf != s.end()));
  return 0;
}
