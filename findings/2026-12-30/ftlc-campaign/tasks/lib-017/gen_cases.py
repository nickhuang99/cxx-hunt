STD = 'C++23'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("unordered-set", "unordered_set::unordered_set", "C++23", "unordered_set 构造/insert/contains/count/erase；只比 size/count/返回值，不打印遍历序（实现定义）",
"""// std::unordered_set (C++23) — %(P)scontainer/unordered_set/unordered_set.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_set<int> a{1,2,3}; std::unordered_set<int> b = {2,2,3,4};
  auto r = a.insert(2); auto r2 = a.insert(9); std::size_t e1 = a.erase(1);
  std::size_t sa = a.size(), sb = b.size(), c2 = a.count(2), cb2 = b.count(2);
  int found = (a.find(9) != a.end()) ? 1 : 0;
  printf("%%zu %%zu %%d %%d %%zu %%zu %%d %%zu\\n", sa, sb, (int)r.second, (int)r2.second, e1, c2, found, cb2);
  return 0; }"""),
("unordered-map", "unordered_map::unordered_map", "C++23", "unordered_map 构造/operator[]/at/contains/erase；不打印遍历序",
"""// std::unordered_map (C++23) — %(P)scontainer/unordered_map/unordered_map.html
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_map<std::string,int> m = {{"a",1},{"b",2}}; m["c"] = 3; m["a"] += 10;
  std::size_t s = m.size(); int v = m.at("a"); int w = m["c"]; int has = (int)m.contains("b");
  std::size_t e = m.erase("b"); std::size_t cb = m.count("b");
  printf("%%zu %%d %%d %%d %%zu %%zu\\n", s, v, w, has, e, cb);
  return 0; }"""),
("unordered-multiset", "unordered_multiset::unordered_multiset", "C++23", "unordered_multiset（头文件 <unordered_set>）重复计数/equal_range/count(key)/erase(key)",
"""// std::unordered_multiset (C++23) — %(P)scontainer/unordered_multiset/unordered_multiset.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> m{1,1,1,2,3}; m.insert(2);
  auto rg = m.equal_range(1); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s = m.size(), c1 = m.count(1), c2 = m.count(2), c3 = m.count(3);
  std::size_t e2 = m.erase(2); std::size_t c3b = m.count(3);
  printf("%%zu %%zu %%ld %%zu %%zu %%zu %%zu\\n", s, c1, d, c2, e2, c3, c3b);
  return 0; }"""),
("unordered-multimap", "unordered_multimap::unordered_multimap", "C++23", "unordered_multimap（头文件 <unordered_map>）重复键 equal_range 与 erase(key) 返回数",
"""// std::unordered_multimap (C++23) — %(P)scontainer/unordered_multimap/unordered_multimap.html
#include <unordered_map>
#include <string>
#include <cstdio>
int main(){ std::unordered_multimap<std::string,int> m{{"k",1},{"k",2},{"j",3}}; m.emplace("k", 4);
  auto rg = m.equal_range("k"); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s = m.size(), ck = m.count("k"); std::size_t e = m.erase("k"); std::size_t s2 = m.size();
  printf("%%zu %%zu %%ld %%zu %%zu\\n", s, ck, d, e, s2);
  return 0; }"""),
("priority-queue", "priority_queue::priority_queue", "C++23", "priority_queue 大顶/小顶 push/top/pop 顺序（输出确定）",
"""// std::priority_queue (C++23) — %(P)scontainer/priority_queue/priority_queue.html
#include <queue>
#include <vector>
#include <functional>
#include <cstdio>
int main(){ std::priority_queue<int> pq; for (int x : {3,1,4,1,5}) pq.push(x);
  std::priority_queue<int, std::vector<int>, std::greater<int>> mn; for (int x : {3,1,4,1,5}) mn.push(x);
  printf("%%zu %%d", pq.size(), pq.top()); while (!pq.empty()) { printf(" %%d", pq.top()); pq.pop(); }
  printf(" |"); while (!mn.empty()) { printf(" %%d", mn.top()); mn.pop(); } printf("\\n"); return 0; }"""),
("queue", "queue::queue", "C++23", "queue push/front/back/pop/size 与 deque 构造",
"""// std::queue (C++23) — %(P)scontainer/queue/queue.html
#include <queue>
#include <deque>
#include <cstdio>
int main(){ std::deque<int> d{1,2}; std::queue<int> q(d); q.push(3); q.push(4);
  std::size_t s1 = q.size(); printf("%%zu %%d %%d", s1, q.front(), q.back()); q.pop();
  printf(" %%d %%zu\\n", q.front(), q.size()); return 0; }"""),
("stack", "stack::stack", "C++23", "stack 构造穿透：非法形式 stack<int>(vector<int>&)（默认 Container 是 deque，vector 不可转换）gcc/clang 拒、ftlc 经无约束 C2 模板构造接受 → DIFF（repro_min.cpp；probe_queue/probe_move 同根；probe_valid 合法形式三方一致）",
"""// std::stack (C++23) — %(P)scontainer/stack/stack.html
#include <stack>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; std::stack<int> s(v); s.push(3);
  std::size_t s1 = s.size(); int t1 = s.top();
  printf("%%zu %%d\\n", s1, t1); return 0; }"""),
("flat-set", "flat_set::flat_set", "C++23", "flat_set 有序去重 / insert 重复 / contains / erase / 有序遍历",
"""// std::flat_set (C++23) — %(P)scontainer/flat_set/flat_set.html
#include <flat_set>
#include <cstdio>
int main(){ std::flat_set<int> fs{3,1,2,1}; auto r = fs.insert(2); auto r2 = fs.insert(0);
  std::size_t s1 = fs.size(), e = fs.erase(1); int has3 = (int)fs.contains(3), has1 = (int)fs.contains(1);
  printf("%%zu %%d %%d %%d %%zu %%d:", s1, (int)r.second, (int)r2.second, has3, e, has1);
  for (int x : fs) printf(" %%d", x); printf("\\n"); return 0; }"""),
("flat-map", "flat_map::flat_map", "C++23", "flat_map operator[]/at/contains/erase + 有序键遍历（auto&& 取 pair<const int&,int&>）",
"""// std::flat_map (C++23) — %(P)scontainer/flat_map/flat_map.html
#include <flat_map>
#include <cstdio>
int main(){ std::flat_map<int,int> fm; fm[2] = 20; fm[1] = 10; fm[2] += 5;
  std::size_t s1 = fm.size(); int a1 = fm.at(1), a2 = fm[2]; int has = (int)fm.contains(1);
  std::size_t e = fm.erase(1);
  printf("%%zu %%d %%d %%d %%zu:", s1, a1, a2, has, e);
  for (auto&& kv : fm) printf(" (%%d,%%d)", kv.first, kv.second); printf("\\n"); return 0; }"""),
("flat-multiset", "flat_multiset::flat_multiset", "C++23", "flat_multiset（头文件 <flat_set>）重复保留 / equal_range / count / 有序遍历",
"""// std::flat_multiset (C++23) — %(P)scontainer/flat_multiset/flat_multiset.html
#include <flat_set>
#include <cstdio>
int main(){ std::flat_multiset<int> fm{3,1,3,2}; fm.insert(3);
  auto rg = fm.equal_range(3); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s1 = fm.size(), c3 = fm.count(3), e = fm.erase(3);
  printf("%%zu %%zu %%ld %%zu:", s1, c3, d, e);
  for (int x : fm) printf(" %%d", x); printf("\\n"); return 0; }"""),
("flat-multimap", "flat_multimap::flat_multimap", "C++23", "flat_multimap（头文件 <flat_map>）重复键 equal_range 计数 / erase(key) / 有序遍历",
"""// std::flat_multimap (C++23) — %(P)scontainer/flat_multimap/flat_multimap.html
#include <flat_map>
#include <cstdio>
int main(){ std::flat_multimap<int,int> fm; fm.emplace(1,10); fm.emplace(1,11); fm.emplace(2,5);
  auto rg = fm.equal_range(1); long d = 0; for (auto it = rg.first; it != rg.second; ++it) ++d;
  std::size_t s1 = fm.size(), c1 = fm.count(1), e = fm.erase(1);
  printf("%%zu %%zu %%ld %%zu:", s1, c1, d, e);
  for (auto&& kv : fm) printf(" (%%d,%%d)", kv.first, kv.second); printf("\\n"); return 0; }"""),
("ranges", "ranges", "C++23", "std::ranges：iota/reverse/sort + filter 视图 + ranges::count 穿透",
"""// std::ranges (C++23) — %(P)sranges.html
#include <ranges>
#include <vector>
#include <numeric>
#include <algorithm>
#include <cstdio>
int main(){ std::vector<int> v(6); std::ranges::iota(v, 1); std::ranges::reverse(v);
  std::ranges::sort(v);
  auto ev = v | std::views::filter([](int x){ return x %% 2 == 0; });
  int sum = 0; for (int x : ev) sum += x;
  printf("%%d %%d %%d %%zu\\n", v.front(), v.back(), sum, (size_t)std::ranges::count(v, 3)); return 0; }"""),
("slide-iter-deref", "slide_view::iterator::operator*", "C++23", "views::slide 迭代器解引用得窗口（operator*），检查窗口 size/front/back 与 ++ 后的下一窗口",
"""// slide_view::iterator::operator* (C++23) — %(P)sranges/slide_view/iterator/operator_star_.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto sv = std::views::slide(v, 3);
  auto it = sv.begin(); auto w = *it; std::size_t wn = w.size(); int wf = w.front(), wb = w.back();
  ++it; auto w2 = *it;
  printf("%%zu %%d %%d | %%d %%d\\n", wn, wf, wb, (int)w2.front(), (int)w2.back()); return 0; }"""),
("slide-iter-index", "slide_view::iterator::operator[]", "C++23", "views::slide 迭代器 operator[](n) 取第 n 个窗口",
"""// slide_view::iterator::operator[] (C++23) — %(P)sranges/slide_view/iterator/operator_at.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto sv = std::views::slide(v, 3);
  auto it = sv.begin(); auto w = it[1];
  printf("%%zu %%d %%d\\n", w.size(), w.front(), w.back()); return 0; }"""),
("stride-iter-cmp", "stride_view::iterator::operator cmp", "C++23", "views::stride 迭代器 ==/!= 遍历计数与 b==begin",
"""// stride_view::iterator::operator cmp (C++23) — %(P)sranges/stride_view/iterator/operator_cmp.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5,6}; auto sv = std::views::stride(v, 2);
  auto b = sv.begin(); auto e = sv.end(); int n = 0, sum = 0;
  for (auto it = b; it != e; ++it) { ++n; sum += *it; }
  printf("%%d %%d %%d %%d\\n", n, sum, (int)(b == sv.begin()), (int)(b != e)); return 0; }"""),
("stride-iter-arith2", "stride_view::iterator::operator+= / -= (arith2)", "C++23", "views::stride 迭代器 += / -= 后取值与 distance",
"""// stride_view::iterator::operator+= / operator-= (C++23) — %(P)sranges/stride_view/iterator/operator_arith2.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,10,20,30,40,50}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin(); it += 2; int a = *it; it -= 1; int b = *it;
  printf("%%d %%d %%ld\\n", a, b, (long)(sv.end() - sv.begin())); return 0; }"""),
("stride-iter-move", "stride_view::iterator::iter_move", "C++23", "ranges::iter_move(stride_iterator) 返回底层元素右值引用（is_same int&&）",
"""// stride_view::iterator iter_move (C++23) — %(P)sranges/stride_view/iterator/iter_move.html
#include <ranges>
#include <vector>
#include <type_traits>
#include <cstdio>
int main(){ std::vector<int> v{5,6,7,8}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin();
  auto&& r = std::ranges::iter_move(it);
  printf("%%d %%d\\n", (int)std::is_same_v<decltype(r), int&&>, (int)r);
  return 0; }"""),
("stride-iter-swap", "stride_view::iterator::iter_swap", "C++23", "ranges::iter_swap 交换 views::stride 两个迭代器指向的底层元素",
"""// stride_view::iterator iter_swap (C++23) — %(P)sranges/stride_view/iterator/iter_swap.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto sv = std::views::stride(v, 2);
  auto a = sv.begin(); auto b = a; ++b;
  std::ranges::iter_swap(a, b);
  printf("%%d %%d %%d %%d\\n", v[0], v[1], v[2], v[3]); return 0; }"""),
("stride-iter-deref", "stride_view::iterator::operator*", "C++23", "views::stride 迭代器解引用取值并 ++",
"""// stride_view::iterator::operator* (C++23) — %(P)sranges/stride_view/iterator/operator_star_.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{2,4,6,8,10}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin(); int a = *it; ++it; int b = *it;
  printf("%%d %%d %%d\\n", a, b, *sv.begin()); return 0; }"""),
("stride-iter-index", "stride_view::iterator::operator[]", "C++23", "views::stride 迭代器 operator[](n) 跳过 n 步取值",
"""// stride_view::iterator::operator[] (C++23) — %(P)sranges/stride_view/iterator/operator_at.html
#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{2,4,6,8,10,12}; auto sv = std::views::stride(v, 2);
  auto it = sv.begin();
  printf("%%d %%d %%d\\n", it[0], it[1], it[2]); return 0; }"""),
]
