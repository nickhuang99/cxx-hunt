STD = 'C++20'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("cpo", "standard library/cpo", "C++20", 'CPO 定制点：ranges::iter_move 的 ADL 重载值范畴丢失（左值/右值都走 const 重载）与 ranges::iter_swap 的 ADL 定制走 const 重载（mut 实例）——两者均命中已知 open issue #1056 第 1/2 节（-std=c++20 下同样复现）；证据见本目录 repro_min.cpp / repro_swap.cpp / dedup-search.txt / issue-draft.md', """// Customization point object (C++20) — %(P)sranges/cpo.html
#include <ranges>
#include <iterator>
#include <cstdio>
struct I { int value = 7;
  const int& operator*() const { return value; }
  friend int iter_move(I&) { return 1; }
  friend int iter_move(const I&) { return 2; }
  friend int iter_move(I&&) { return 3; } };
struct J { int* p; int& operator*() const { return *p; }
  friend void iter_swap(J& a, J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; *a.p += 100; }
  friend void iter_swap(const J& a, const J& b) { int t = *a.p; *a.p = *b.p; *b.p = t; } };
struct NoReadable { int v; };
template <class T> concept HasIterSwap = requires(T a, T b) { std::ranges::iter_swap(a, b); };
int main(){
  I i; const I c;
  printf("move=%d %d %d\\n", std::ranges::iter_move(i), std::ranges::iter_move(c), std::ranges::iter_move(I{}));
  int x = 1, y = 2; J a{&x}, b{&y};
  std::ranges::iter_swap(a, b);
  printf("swap=%d %d\\n", x, y);
  int u = 1, v = 2; std::ranges::swap(u, v);
  int arr[3] = {4, 5, 6};
  printf("cpo=%d %d %d %ld\\n", u, v, arr[2], (long)std::ranges::size(arr));
  printf("constrained=%d\\n", (int)HasIterSwap<NoReadable>);
  return 0; }"""),
("synth-three-way", "standard library/synth-three-way", "C++20", 'synth-three-way：ranges::max_element 对仅 <=> 的类型走 <=>、对仅 < 的类型回退 <；array 的 operator< 亦用 synth-three-way', """// synth-three-way (C++20) — %(P)sstandard_library/synth-three-way.html
#include <compare>
#include <algorithm>
#include <array>
#include <functional>
#include <cstdio>
struct OnlyLess { int v; };
bool operator<(const OnlyLess& a, const OnlyLess& b){ return a.v < b.v; }
struct WithSpaceship { int v; auto operator<=>(const WithSpaceship&) const = default; };
int main(){
  OnlyLess l[3] = {{3},{9},{4}};
  WithSpaceship s[3] = {{3},{9},{4}};
  OnlyLess* lm = std::ranges::max_element(l, std::less<>{});
  WithSpaceship* sm = std::ranges::max_element(s);
  std::array<OnlyLess,2> a1{OnlyLess{1}, OnlyLess{2}}, a2{OnlyLess{1}, OnlyLess{5}};
  printf("%d %d %d %d\\n", lm->v, sm->v, (int)(a1 < a2), (int)(a2 <= a1));
  return 0; }"""),
("ranges-push-heap", "algorithm/ranges/push_heap", "P0896R4", 'ranges::push_heap：把尾部新元素上浮进堆；ranges::push_heap 标准用法', """// std::ranges::push_heap (C++20) — %(P)salgorithm/ranges/push_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1, 5, 6, 9, 4};
  std::ranges::push_heap(v.begin(), v.end() - 1);   // 先使前4个成堆
  std::ranges::push_heap(v.begin(), v.end());
  printf("%d %d\\n", v[0], (int)std::ranges::is_heap(v.begin(), v.end())); return 0; }"""),
("ranges-pop-heap", "algorithm/ranges/pop_heap", "P0896R4", 'ranges::pop_heap：堆顶降到尾部并恢复前缀堆；ranges::pop_heap 标准用法', """// std::ranges::pop_heap (C++20) — %(P)salgorithm/ranges/pop_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{6, 5, 4, 1};
  std::ranges::make_heap(v.begin(), v.end());
  std::ranges::pop_heap(v.begin(), v.end());
  printf("%d %d %d\\n", v.back(), v[0], (int)std::ranges::is_heap(v.begin(), v.end() - 1)); return 0; }"""),
("ranges-make-heap", "algorithm/ranges/make_heap", "P0896R4", 'ranges::make_heap：带比较器 + 投影构建小顶堆；ranges::make_heap 带 greater<>', """// std::ranges::make_heap (C++20) — %(P)salgorithm/ranges/make_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3, 1, 4, 1, 5};
  std::ranges::make_heap(v.begin(), v.end(), std::greater<>{});
  printf("%d %d\\n", v[0], (int)std::ranges::is_heap(v.begin(), v.end(), std::greater<>{})); return 0; }"""),
("ranges-sort-heap", "algorithm/ranges/sort_heap", "P0896R4", 'ranges::sort_heap：堆排序成升序；ranges::sort_heap 标准用法', """// std::ranges::sort_heap (C++20) — %(P)salgorithm/ranges/sort_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{3, 1, 4, 1, 5};
  std::ranges::make_heap(v.begin(), v.end());
  std::ranges::sort_heap(v.begin(), v.end());
  printf("%d %d %d %d %d\\n", v[0], v[1], v[2], v[3], v[4]); return 0; }"""),
("ranges-is-heap", "algorithm/ranges/is_heap", "P0896R4", 'ranges::is_heap：默认与自定义比较器；ranges::is_heap 边界', """// std::ranges::is_heap (C++20) — %(P)salgorithm/ranges/is_heap.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9, 5, 6}; std::vector<int> u{1, 2, 3};
  printf("%d %d %d\\n", (int)std::ranges::is_heap(v), (int)std::ranges::is_heap(u),
         (int)std::ranges::is_heap(u, std::greater<>{})); return 0; }"""),
("ranges-is-heap-until", "algorithm/ranges/is_heap_until", "P0896R4", 'ranges::is_heap_until：返回首个破坏堆序的位置偏移；ranges::is_heap_until 偏移', """// std::ranges::is_heap_until (C++20) — %(P)salgorithm/ranges/is_heap_until.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9, 5, 6, 7, 1};
  auto it = std::ranges::is_heap_until(v);
  printf("%ld\\n", (long)(it - v.begin()));
  std::vector<int> w{9, 5, 6};
  printf("%ld\\n", (long)(std::ranges::is_heap_until(w) - w.begin())); return 0; }"""),
("ranges-max", "algorithm/ranges/max", "P0896R4", 'ranges::max：range 形式 + initializer_list + 投影；ranges::max 投影', """// std::ranges::max (C++20) — %(P)salgorithm/ranges/max.html
#include <algorithm>
#include <vector>
#include <cstdio>
#include <initializer_list>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  printf("%d %d %d\\n", std::ranges::max(v, {}, &P::k).k,
         std::ranges::max({4, 9, 2}),
         std::ranges::max(3, 7)); return 0; }"""),
("ranges-max-element", "algorithm/ranges/max_element", "P0896R4", 'ranges::max_element：返回迭代器，投影取字段；ranges::max_element 投影', """// std::ranges::max_element (C++20) — %(P)salgorithm/ranges/max_element.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  auto it = std::ranges::max_element(v, {}, &P::k);
  printf("%ld %d\\n", (long)(it - v.begin()), it->k); return 0; }"""),
("ranges-min", "algorithm/ranges/min", "P0896R4", 'ranges::min：range 形式 + initializer_list + 投影；ranges::min 投影', """// std::ranges::min (C++20) — %(P)salgorithm/ranges/min.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  printf("%d %d %d\\n", std::ranges::min(v, {}, &P::k).k,
         std::ranges::min({4, 9, 2}),
         std::ranges::min(3, 7)); return 0; }"""),
("ranges-min-element", "algorithm/ranges/min_element", "P0896R4", 'ranges::min_element：返回迭代器，投影取字段；ranges::min_element 投影', """// std::ranges::min_element (C++20) — %(P)salgorithm/ranges/min_element.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct P { int k; };
int main(){ std::vector<P> v{{2}, {8}, {5}};
  auto it = std::ranges::min_element(v, {}, &P::k);
  printf("%ld %d\\n", (long)(it - v.begin()), it->k); return 0; }"""),
("ranges-minmax", "algorithm/ranges/minmax", "P0896R4", 'ranges::minmax：返回 pair<min,max>；ranges::minmax 双形式', """// std::ranges::minmax (C++20) — %(P)salgorithm/ranges/minmax.html
#include <algorithm>
#include <cstdio>
int main(){ auto r = std::ranges::minmax({4, 9, 2});
  auto s = std::ranges::minmax(3, 7);
  printf("%d %d %d %d\\n", r.min, r.max, s.min, s.max); return 0; }"""),
("ranges-minmax-element", "algorithm/ranges/minmax_element", "P0896R4", 'ranges::minmax_element：返回 minmax_result 迭代器对；ranges::minmax_element', """// std::ranges::minmax_element (C++20) — %(P)salgorithm/ranges/minmax_element.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{5, 1, 9, 3};
  auto r = std::ranges::minmax_element(v);
  printf("%ld %d %ld %d\\n", (long)(r.min - v.begin()), *r.min, (long)(r.max - v.begin()), *r.max); return 0; }"""),
("ranges-clamp", "algorithm/ranges/clamp", "P0896R4", 'ranges::clamp：下夹/上夹/夹内三态；ranges::clamp 三态', """// std::ranges::clamp (C++20) — %(P)salgorithm/ranges/clamp.html
#include <algorithm>
#include <cstdio>
int main(){ printf("%d %d %d\\n", std::ranges::clamp(0, 1, 5), std::ranges::clamp(9, 1, 5), std::ranges::clamp(3, 1, 5)); return 0; }"""),
("ranges-lexicographical-compare", "algorithm/ranges/lexicographical_compare", "P0896R4", 'ranges::lexicographical_compare：前缀/相等/字典序；ranges::lexicographical_compare 三态', """// std::ranges::lexicographical_compare (C++20) — %(P)salgorithm/ranges/lexicographical_compare.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1, 2, 3}, b{1, 2, 4}, c{1, 2, 3, 0};
  printf("%d %d %d %d\\n", (int)std::ranges::lexicographical_compare(a, b),
         (int)std::ranges::lexicographical_compare(b, a),
         (int)std::ranges::lexicographical_compare(a, c),
         (int)std::ranges::lexicographical_compare(a, a)); return 0; }"""),
("ranges-next-permutation", "algorithm/ranges/next_permutation", "P0896R4", 'ranges::next_permutation：返回 next_permutation_result{found, in}；ranges::next_permutation 环绕', """// std::ranges::next_permutation (C++20) — %(P)salgorithm/ranges/next_permutation.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1, 2, 3};
  auto r = std::ranges::next_permutation(v);
  printf("%d %d %d %d\\n", (int)r.found, v[0], v[1], v[2]);
  std::vector<int> w{3, 2, 1};
  auto r2 = std::ranges::next_permutation(w);
  printf("%d %d %d %d\\n", (int)r2.found, w[0], w[1], w[2]); return 0; }"""),
("ranges-prev-permutation", "algorithm/ranges/prev_permutation", "P0896R4", 'ranges::prev_permutation：返回 prev_permutation_result{found, in}；ranges::prev_permutation 环绕', """// std::ranges::prev_permutation (C++20) — %(P)salgorithm/ranges/prev_permutation.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1, 3, 2};
  auto r = std::ranges::prev_permutation(v);
  printf("%d %d %d %d\\n", (int)r.found, v[0], v[1], v[2]);
  std::vector<int> w{1, 2, 3};
  auto r2 = std::ranges::prev_permutation(w);
  printf("%d %d %d %d\\n", (int)r2.found, w[0], w[1], w[2]); return 0; }"""),
("ranges-is-permutation", "algorithm/ranges/is_permutation", "P0896R4", 'ranges::is_permutation：range-range 与 range-iterator 两重载；ranges::is_permutation 两形式', """// std::ranges::is_permutation (C++20) — %(P)salgorithm/ranges/is_permutation.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1, 2, 3}, b{3, 1, 2}, c{1, 2, 4};
  printf("%d %d %d\\n", (int)std::ranges::is_permutation(a, b),
         (int)std::ranges::is_permutation(a, c),
         (int)std::ranges::is_permutation(a.begin(), a.end(), b.begin(), b.end())); return 0; }"""),
("header-syncstream", "header/syncstream", "P0053R7", '<syncstream>：osyncstream 写 ostringstream 并 emit；<syncstream> osyncstream 穿透', """// Standard library header <syncstream> (C++20) — %(P)header/syncstream.html
#include <syncstream>
#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream oss;
  { std::osyncstream os(oss); os << "abc" << 42 << '\\n'; os.emit(); }
  std::string s = oss.str();
  printf("%d %d %s", (int)s.size(), (int)(s == "abc42\\n"), s.c_str()); return 0; }"""),
]
