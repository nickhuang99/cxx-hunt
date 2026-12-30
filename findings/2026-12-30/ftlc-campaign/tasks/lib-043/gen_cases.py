STD = 'C++17'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("result-of", "result_of / invoke_result", "C++17", "result_of_t 与 invoke_result_t（函数对象，-std=c++17 下 result_of 仍可用，deprecated）",
"""// std::result_of (C++17) — %(P)stypes/result_of.html
#include <type_traits>
#include <cstdio>
struct F { int operator()(int) const; };
int main(){ printf("%d %d %d\\n", (int)std::is_same<std::result_of<F(int)>::type, int>::value,
  (int)std::is_same<std::invoke_result_t<F, int>, int>::value,
  (int)std::is_same<std::result_of_t<F(double)>, int>::value); return 0; }"""),
("void-t", "void_t", "C++17", "void_t SFINAE 探测",
"""// std::void_t (C++17) — %(P)stypes/void_t.html
#include <type_traits>
#include <cstdio>
template<class T, class = void> struct HasType : std::false_type {};
template<class T> struct HasType<T, std::void_t<typename T::type>> : std::true_type {};
struct A { using type = int; };
int main(){ printf("%d %d\\n", (int)HasType<A>::value, (int)HasType<int>::value); return 0; }"""),
("integral-constant", "integral_constant", "C++17", "integral_constant 类型字面量",
"""// std::integral_constant (C++17) — %(P)stypes/integral_constant.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d %d\\n", (int)std::integral_constant<bool,true>::value, (int)std::true_type::value, (int)std::is_same_v<std::true_type, std::integral_constant<bool,true>>); return 0; }"""),
("uncaught-exception", "uncaught_exception", "C++17", "uncaught_exceptions（C++17 新 API）与 uncaught_exception",
"""// std::uncaught_exception (C++17) — %(P)serror/uncaught_exception.html
#include <exception>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::uncaught_exception(), std::uncaught_exceptions()); return 0; }"""),
("sequence-container", "SequenceContainer", "C++17", "SequenceContainer 具名要求：vector 满足",
"""// C++ named requirement: SequenceContainer (C++17) — %(P)snamed_req/SequenceContainer.html
#include <vector>
#include <list>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; std::list<int> l{4,5};
  printf("%zu %zu %d\\n", v.size(), l.size(), v.front()); return 0; }"""),
("random-access-iterator", "RandomAccessIterator", "C++17", "LegacyRandomAccessIterator：vector 迭代器随机访问",
"""// C++ named requirement: LegacyRandomAccessIterator (C++17) — %(P)snamed_req/RandomAccessIterator.html
#include <vector>
#include <iterator>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto it = v.begin();
  printf("%d %d %d\\n", it[3], (int)(*(it+2)), (int)(v.end()-it)); return 0; }"""),
("timed-mutex", "TimedMutex", "C++17", "TimedMutex：timed_mutex try_lock_for",
"""// C++ named requirement: TimedMutex (C++17) — %(P)snamed_req/TimedMutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::timed_mutex m; bool a = m.try_lock_for(std::chrono::milliseconds(10));
  if (a) m.unlock(); printf("%d\\n", (int)a); return 0; }"""),
("unordered-multimap-cmp", "unordered_multimap::operator==", "C++17", "unordered_multimap 相等比较",
"""// unordered_multimap::operator== (C++17) — %(P)scontainer/unordered_multimap/operator_cmp.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2},{1,3}}, b{{1,3},{1,2}}, c{{1,2}};
  printf("%d %d\\n", (int)(a==b), (int)(a==c)); return 0; }"""),
("unordered-multimap-swap", "unordered_multimap::swap", "C++17", "unordered_multimap 成员 swap（只比 count/size，不比较无序迭代次序）",
"""// unordered_multimap::swap (C++17) — %(P)scontainer/unordered_multimap/swap.html
#include <unordered_map>
#include <cstdio>
int main(){ std::unordered_multimap<int,int> a{{1,2}}, b{{3,4},{5,6}}; a.swap(b);
  printf("%zu %zu %zu %zu\\n", a.size(), b.size(), a.count(3), a.count(1)); return 0; }"""),
("multiset-swap", "multiset::swap", "C++17", "multiset 成员 swap",
"""// multiset::swap (C++17) — %(P)scontainer/multiset/swap.html
#include <set>
#include <cstdio>
int main(){ std::multiset<int> a{1,2,2}, b{3}; a.swap(b); printf("%zu %d\\n", a.size(), *a.begin()); return 0; }"""),
("set-swap", "set::swap", "C++17", "set 成员 swap",
"""// set::swap (C++17) — %(P)scontainer/set/swap.html
#include <set>
#include <cstdio>
int main(){ std::set<int> a{1,2}, b{3,4,5}; a.swap(b); printf("%zu %d\\n", a.size(), *a.begin()); return 0; }"""),
("map-swap", "map::swap", "C++17", "map 成员 swap",
"""// map::swap (C++17) — %(P)scontainer/map/swap.html
#include <map>
#include <cstdio>
int main(){ std::map<int,int> a{{1,10}}, b{{2,20},{3,30}}; a.swap(b);
  printf("%zu %d %d\\n", a.size(), a.begin()->first, a.begin()->second); return 0; }"""),
("map-emplace-hint", "map::emplace_hint", "C++17", "map emplace_hint 返回迭代器",
"""// map::emplace_hint (C++17) — %(P)scontainer/map/emplace_hint.html
#include <map>
#include <cstdio>
int main(){ std::map<int,int> m{{1,10}}; auto it = m.emplace_hint(m.end(), 2, 20);
  auto it2 = m.emplace_hint(m.begin(), 1, 99);
  printf("%d %d %zu\\n", it->first, it2->second, m.size()); return 0; }"""),
("unordered-multiset-swap", "unordered_multiset::swap", "C++17", "unordered_multiset 成员 swap",
"""// unordered_multiset::swap (C++17) — %(P)scontainer/unordered_multiset/swap.html
#include <unordered_set>
#include <cstdio>
int main(){ std::unordered_multiset<int> a{1,1,2}, b{3}; a.swap(b); printf("%zu %d\\n", a.size(), *a.begin()); return 0; }"""),
("directory-iterator-begin", "directory_iterator::begin", "C++17", "directory_iterator begin/end 遍历空目录",
"""// directory_iterator::begin (C++17) — %(P)sfilesystem/directory_iterator/begin.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::error_code ec; fs::directory_iterator it(fs::path("/proc/self/fd"), ec);
  bool ok = !ec; int n = 0; if (ok && it != fs::directory_iterator()) n = 1;
  printf("%d %d\\n", (int)ok, n); return 0; }"""),
("fpos-t", "fpos_t", "C++17", "fpos_t 类型与 fgetpos/fsetpos",
"""// std::fpos_t (C++17) — %(P)sio/c/fpos_t.html
#include <cstdio>
int main(){ std::fpos_t pos; FILE* f = std::tmpfile(); if (!f) return 1;
  std::fputs("abc", f); int r1 = std::fgetpos(f, &pos); std::fseek(f, 0, SEEK_END); int r2 = std::fsetpos(f, &pos);
  int c = std::fgetc(f); std::fclose(f);
  printf("%d %d %d\\n", r1, r2, c); return 0; }"""),
("c-file", "FILE", "C++17", "std::FILE fopen/fwrite/fread/fclose",
"""// std::FILE (C++17) — %(P)sio/c/FILE.html
#include <cstdio>
int main(){ FILE* f = std::tmpfile(); if (!f) return 1; std::fwrite("hi", 1, 2, f); std::rewind(f);
  char b[4] = {0}; size_t n = std::fread(b, 1, 2, f); std::fclose(f);
  printf("%zu %s\\n", n, b); return 0; }"""),
("atomic-is-always-lock-free-1", "atomic::is_always_lock_free (false)", "C++17", "atomic<long long>::is_always_lock_free / is_lock_free 实例化",
"""// std::atomic::is_always_lock_free (C++17) — %(P)satomics/atomic/is_always_lock_free.html
#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{1}; printf("%d %d\\n", (int)a.is_lock_free(), (int)std::atomic<int>::is_always_lock_free); return 0; }"""),
("atomic-is-always-lock-free-2", "atomic::is_always_lock_free (struct)", "C++17", "atomic<T> 对可平凡复制结构体的 is_always_lock_free",
"""// std::atomic::is_always_lock_free (C++17) — %(P)satomics/atomic/is_always_lock_free.html
#include <atomic>
#include <cstdio>
struct P { int x; int y; };
int main(){ printf("%d %d\\n", (int)std::atomic<P>::is_always_lock_free, (int)sizeof(std::atomic<P>) >= sizeof(P)); return 0; }"""),
("lock-guard", "lock_guard", "C++17", "lock_guard 构造/析构加解锁",
"""// std::lock_guard (C++17) — %(P)sthread/lock_guard.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; int x=0; { std::lock_guard<std::mutex> g(m); x = 3; }
  { std::lock_guard<std::mutex> g(m, std::adopt_lock); }
  return 0; }"""),
]
