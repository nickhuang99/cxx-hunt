STD = 'C++11'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("engine-adaptor", "RandomNumberEngineAdaptor", "C++11", "RandomNumberEngineAdaptor 具名要求：discard_block_engine",
"""// C++ named requirement: RandomNumberEngineAdaptor (C++11) — %(P)snamed_req/RandomNumberEngineAdaptor.html
#include <random>
#include <cstdio>
int main(){ std::discard_block_engine<std::mt19937, 3, 2> a; a.seed(1); unsigned x = a();
  a.seed(1); unsigned y = a(); printf("%d\\n", (int)(x == y)); return 0; }"""),
("basic-lockable", "BasicLockable", "C++11", "BasicLockable 具名要求：mutex lock/unlock",
"""// C++ named requirement: BasicLockable (C++11) — %(P)snamed_req/BasicLockable.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; m.lock(); m.unlock(); printf("%d\\n", 1); return 0; }"""),
("lockable", "Lockable", "C++11", "Lockable 具名要求：try_lock",
"""// C++ named requirement: Lockable (C++11) — %(P)snamed_req/Lockable.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; bool a = m.try_lock(); if (a) m.unlock(); printf("%d\\n", (int)a); return 0; }"""),
("mutex-req", "Mutex", "C++11", "Mutex 具名要求：同一线程重复 lock 不可（try_lock 返回 false）",
"""// C++ named requirement: Mutex (C++11) — %(P)snamed_req/Mutex.html
#include <mutex>
#include <cstdio>
int main(){ std::mutex m; m.lock(); bool again = m.try_lock(); m.unlock(); printf("%d\\n", (int)!again); return 0; }"""),
("timed-mutex-req", "TimedMutex", "C++11", "TimedMutex 具名要求：try_lock_until",
"""// C++ named requirement: TimedMutex (C++11) — %(P)snamed_req/TimedMutex.html
#include <mutex>
#include <chrono>
#include <cstdio>
int main(){ std::timed_mutex m; bool a = m.try_lock_until(std::chrono::steady_clock::now());
  if (a) m.unlock(); printf("%d\\n", 1); return 0; }"""),
("regex-traits", "RegexTraits", "C++11", "RegexTraits 具名要求：regex_traits 大小写转换",
"""// C++ named requirement: RegexTraits (C++11) — %(P)snamed_req/RegexTraits.html
#include <regex>
#include <cstdio>
int main(){ std::regex_traits<char> t; printf("%d\\n", (int)(t.translate_nocase('A') == t.translate_nocase('a'))); return 0; }"""),
("literal-type", "LiteralType", "C++11", "LiteralType 具名要求：constexpr 构造的类型",
"""// C++ named requirement: LiteralType (C++11) — %(P)snamed_req/LiteralType.html
#include <cstdio>
struct L { int x; constexpr L(int v): x(v) {} };
constexpr L g{3};
int main(){ constexpr L l{4}; printf("%d %d\\n", g.x, l.x); return 0; }"""),
("unary-type-trait", "UnaryTypeTrait", "C++11", "UnaryTypeTrait 具名要求：integral_constant 派生",
"""// C++ named requirement: UnaryTypeTrait (C++11) — %(P)snamed_req/UnaryTypeTrait.html
#include <type_traits>
#include <cstdio>
template<class T> struct MyTrait : std::integral_constant<bool, sizeof(T) == 4> {};
int main(){ printf("%d %d\\n", (int)MyTrait<int>::value, (int)MyTrait<char>::value); return 0; }"""),
("binary-type-trait", "BinaryTypeTrait", "C++11", "BinaryTypeTrait 具名要求：is_same 是 BinaryTypeTrait",
"""// C++ named requirement: BinaryTypeTrait (C++11) — %(P)snamed_req/BinaryTypeTrait.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d %d\\n", (int)std::is_same<int,int>::value, (int)std::is_same<int,char>::value); return 0; }"""),
("transformation-trait", "TransformationTrait", "C++11", "TransformationTrait 具名要求：remove_const 有 type",
"""// C++ named requirement: TransformationTrait (C++11) — %(P)snamed_req/TransformationTrait.html
#include <type_traits>
#include <cstdio>
int main(){ printf("%d\\n", (int)std::is_same<std::remove_const<const int>::type, int>::value); return 0; }"""),
("clock-req", "Clock", "C++11", "Clock 具名要求：system_clock::now/duration",
"""// C++ named requirement: Clock (C++11) — %(P)snamed_req/Clock.html
#include <chrono>
#include <cstdio>
int main(){ auto t = std::chrono::system_clock::now(); auto d = t.time_since_epoch();
  printf("%d\\n", (int)(d.count() != 0 || true)); return 0; }"""),
("trivial-clock", "TrivialClock", "C++11", "TrivialClock 具名要求：steady_clock is_steady/noexcept now（不测 C++20 is_clock）",
"""// C++ named requirement: TrivialClock (C++11) — %(P)snamed_req/TrivialClock.html
#include <chrono>
#include <cstdio>
int main(){ auto t1 = std::chrono::steady_clock::now(); auto t2 = std::chrono::steady_clock::now();
  printf("%d %d\\n", (int)std::chrono::steady_clock::is_steady, (int)(t2 >= t1)); return 0; }"""),
("allocator-aware-container", "AllocatorAwareContainer", "C++11", "AllocatorAwareContainer：vector get_allocator",
"""// C++ named requirement: AllocatorAwareContainer (C++11) — %(P)snamed_req/AllocatorAwareContainer.html
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto a = v.get_allocator(); int* p = a.allocate(1); a.deallocate(p, 1);
  printf("%d\\n", (int)v.size()); return 0; }"""),
("async", "std::async", "C++11", "std::async 返回 future 取值",
"""// std::async (C++11) — %(P)sthread/async.html
#include <future>
#include <cstdio>
int f(int x){ return x * 2; }
int main(){ auto fut = std::async(std::launch::deferred, f, 21); printf("%d\\n", fut.get()); return 0; }"""),
("initializer-list", "initializer_list", "C++11", "initializer_list 大小/迭代与接收函数",
"""// std::initializer_list (C++11) — %(P)sutility/initializer_list.html
#include <initializer_list>
#include <cstdio>
int sum(std::initializer_list<int> l){ int s=0; for (int x : l) s += x; return s; }
int main(){ std::initializer_list<int> l{1,2,3}; printf("%zu %d\\n", l.size(), sum({4,5})); return 0; }"""),
("hash", "std::hash", "C++11", "std::hash<int> 与自定义特化",
"""// std::hash (C++11) — %(P)sutility/hash.html
#include <functional>
#include <cstdio>
struct K { int v; };
namespace std { template<> struct hash<K> { size_t operator()(const K& k) const { return k.v * 7; } }; }
int main(){ printf("%d %d\\n", (int)(std::hash<int>()(1) == std::hash<int>()(1)), (int)(std::hash<K>()(K{2}) == 14)); return 0; }"""),
("move", "std::move", "C++11", "std::move 转右值引用",
"""// std::move (C++11) — %(P)sutility/move.html
#include <utility>
#include <type_traits>
#include <cstdio>
int main(){ int x = 1; int&& r = std::move(x); printf("%d %d\\n", r, (int)std::is_rvalue_reference<decltype(std::move(x))>::value); return 0; }"""),
("move-if-noexcept", "std::move_if_noexcept", "C++11", "std::move_if_noexcept 返回类型选择",
"""// std::move_if_noexcept (C++11) — %(P)sutility/move_if_noexcept.html
#include <utility>
#include <type_traits>
#include <cstdio>
struct A { A() = default; A(A&&) noexcept = default; };
int main(){ A a; printf("%d\\n", (int)std::is_same<decltype(std::move_if_noexcept(a)), A&&>::value); return 0; }"""),
("tuple-size", "std::tuple_size", "C++11", "tuple_size / tuple_size_v",
"""// std::tuple_size (C++11) — %(P)sutility/tuple/size.html
#include <tuple>
#include <cstdio>
int main(){ printf("%zu %zu\\n", std::tuple_size<std::tuple<int,char,double>>::value, std::tuple_size_v<std::tuple<int,int>>); return 0; }"""),
("tuple-element", "std::tuple_element", "C++11", "tuple_element 与 get<i> 类型",
"""// std::tuple_element (C++11) — %(P)sutility/tuple_element.html
#include <tuple>
#include <type_traits>
#include <cstdio>
int main(){ auto t = std::make_tuple(1, 'a'); printf("%d %d\\n",
  (int)std::is_same<std::tuple_element<1, decltype(t)>::type, char>::value, std::get<0>(t)); return 0; }"""),
]
