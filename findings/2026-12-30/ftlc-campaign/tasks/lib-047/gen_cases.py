STD = 'C++17'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("path-hash-value", "filesystem::path::hash_value", "C++17", "path 哈希一致（hash_value 为 libstdc++ 扩展；用 std::hash）",
"""// filesystem::path::hash_value (C++17) — %(P)sfilesystem/path/hash_value.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("a/b"), b("a/b"); std::hash<fs::path> h; printf("%d\\n", (int)(h(a)==h(b))); return 0; }"""),
("path-cmp", "filesystem::path operator cmp", "C++17", "path 比较 < / ==",
"""// filesystem::path comparison (C++17) — %(P)sfilesystem/path/operator_cmp.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path a("ab"), b("b"); printf("%d %d\\n", (int)(a<b), (int)(a==fs::path("ab"))); return 0; }"""),
("path-slash", "filesystem::path operator /", "C++17", "path operator/ 追加分隔",
"""// filesystem::path::operator/ (C++17) — %(P)sfilesystem/path/operator_slash.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p = fs::path("a") / "b" / fs::path("c.txt");
  fs::path q = fs::path("x") / "/abs"; printf("%s %s\\n", p.string().c_str(), q.string().c_str()); return 0; }"""),
("path-ltltgtgt", "filesystem::path operator<<>>", "C++17", "path 流输出/输入（带引号）",
"""// filesystem::path operator<< >> (C++17) — %(P)sfilesystem/path/operator_ltltgtgt.html
#include <filesystem>
#include <sstream>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ std::ostringstream os; os << fs::path("a/b c"); std::string s = os.str();
  std::istringstream is(s); fs::path p; is >> p; printf("%s\\n", p.string().c_str()); return 0; }"""),
("filesystem-overview", "filesystem library", "C++17", "filesystem 库页：path/absolute/lexically_normal",
"""// Filesystem library (C++17) — %(P)sfilesystem.html
#include <filesystem>
#include <cstdio>
namespace fs = std::filesystem;
int main(){ fs::path p("a/./b/../c"); printf("%s %d\\n", p.lexically_normal().string().c_str(), (int)p.is_absolute()); return 0; }"""),
("extent", "extent", "C++17", "extent 类型特性",
"""// std::extent (C++17) — %(P)stypes/extent.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%zu %zu %zu\\n", std::extent<int[3]>::value, std::extent<int[]>::value, std::extent<int[2][4], 1>::value); return 0; }"""),
("is-abstract", "is_abstract", "C++17", "is_abstract 类类型",
"""// std::is_abstract (C++17) — %(P)stypes/is_abstract.html
#include <type_traits>
#include <cstdio>
struct A { virtual void f() = 0; };
struct B { virtual void f(); };
int main(){ printf("%d %d %d\\n", (int)std::is_abstract<A>::value, (int)std::is_abstract<B>::value, (int)std::is_abstract<int>::value); return 0; }"""),
("is-scoped-enum", "is_scoped_enum", "C++17", "is_scoped_enum（C++23 特性，-std=c++17 下三方实测）",
"""// std::is_scoped_enum (C++17) — %(P)stypes/is_scoped_enum.html
#include <type_traits>
#include <cstdio>
enum class E { A }; enum U { B };
int main(){ printf("%d %d\\n", (int)std::is_scoped_enum<E>::value, (int)std::is_scoped_enum<U>::value); return 0; }"""),
("remove-cvref", "remove_cvref", "C++17", "remove_cvref_t（C++20 特性）",
"""// std::remove_cvref (C++17) — %(P)stypes/remove_cvref.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\\n", (int)std::is_same<std::remove_cvref_t<const volatile int&>, int>::value); return 0; }"""),
("enable-if", "enable_if", "C++17", "enable_if SFINAE",
"""// std::enable_if (C++17) — %(P)stypes/enable_if.html
#include <type_traits>
#include <cstdio>
template<class T> typename std::enable_if<std::is_integral<T>::value, int>::type f(T){ return 1; }
template<class T> typename std::enable_if<!std::is_integral<T>::value, int>::type f(T){ return 2; }
int main(){ printf("%d %d\\n", f(3), f(2.5)); return 0; }"""),
("has-virtual-destructor", "has_virtual_destructor", "C++17", "has_virtual_destructor 特性",
"""// std::has_virtual_destructor (C++17) — %(P)stypes/has_virtual_destructor.html
#include <type_traits>
#include <cstdio>
struct A { virtual ~A(); };
struct B {};
int main(){ printf("%d %d\\n", (int)std::has_virtual_destructor<A>::value, (int)std::has_virtual_destructor<B>::value); return 0; }"""),
("accumulate", "accumulate", "C++17", "accumulate 求和与自定义运算",
"""// std::accumulate (C++17) — %(P)salgorithm/accumulate.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4};
  printf("%d %d\\n", std::accumulate(v.begin(), v.end(), 0), std::accumulate(v.begin(), v.end(), 1, [](int a, int b){ return a*b; })); return 0; }"""),
("partial-sum", "partial_sum", "C++17", "partial_sum 前缀和",
"""// std::partial_sum (C++17) — %(P)salgorithm/partial_sum.html
#include <numeric>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, o(4); std::partial_sum(v.begin(), v.end(), o.begin());
  printf("%d %d %d\\n", o[0], o[2], o[3]); return 0; }"""),
("algorithm-overview", "algorithms library", "C++17", "算法库页：transform/copy_if",
"""// Algorithms library (C++17) — %(P)salgorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}, o(4); std::transform(v.begin(), v.end(), o.begin(), [](int x){ return x*2; });
  printf("%d %d\\n", o[1], o[3]); return 0; }"""),
("minmax", "minmax", "C++17", "minmax 返回 pair",
"""// std::minmax (C++17) — %(P)salgorithm/minmax.html
#include <algorithm>
#include <cstdio>
int main(){ auto p = std::minmax({3, 1, 4}); printf("%d %d\\n", p.first, p.second); return 0; }"""),
("for-each", "for_each", "C++17", "for_each 返回函数对象（C++17 起返回 std::for_each_result）",
"""// std::for_each (C++17) — %(P)salgorithm/for_each.html
#include <algorithm>
#include <vector>
#include <cstdio>
struct Count { int n = 0; void operator()(int){ ++n; } };
int main(){ std::vector<int> v{1,2,3};
  Count c = std::for_each(v.begin(), v.end(), Count{});
  printf("%d %d\\n", c.n, v[2]); return 0; }"""),
("algorithm-overview-2", "algorithms library", "C++17", "算法库页：remove_if/unique",
"""// Algorithms library (C++17) — %(P)salgorithm.html
#include <algorithm>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,2,3,4}; v.erase(std::unique(v.begin(), v.end()), v.end());
  printf("%zu %d\\n", v.size(), v[2]); return 0; }"""),
("clock-req", "Clock", "C++17", "Clock 具名要求：steady_clock 满足",
"""// C++ named requirement: Clock (C++17) — %(P)snamed_req/Clock.html
#include <chrono>
#include <cstdio>
int main(){ auto t1 = std::chrono::steady_clock::now(); auto t2 = std::chrono::steady_clock::now();
  printf("%d %d\\n", (int)std::chrono::steady_clock::is_steady, (int)(t2 >= t1)); return 0; }"""),
("recursive-timed-mutex", "recursive_timed_mutex", "C++17", "recursive_timed_mutex try_lock_for 递归",
"""// std::recursive_timed_mutex (C++17) — %(P)sthread/recursive_timed_mutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::recursive_timed_mutex m; bool a = m.try_lock_for(std::chrono::milliseconds(5));
  bool b = m.try_lock_for(std::chrono::milliseconds(5)); if (b) m.unlock(); if (a) m.unlock();
  printf("%d %d\\n", (int)a, (int)b); return 0; }"""),
("unique-lock", "unique_lock", "C++17", "unique_lock 延迟加锁/释放/重新加锁",
"""// std::unique_lock (C++17) — %(P)sthread/unique_lock.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; std::unique_lock<std::mutex> lk(m, std::defer_lock);
  bool before = lk.owns_lock(); lk.lock(); bool mid = lk.owns_lock(); lk.unlock(); lk.lock();
  printf("%d %d %d\\n", (int)before, (int)mid, (int)lk.owns_lock()); return 0; }"""),
]
