STD = "c++23"
FEATURES = [
 dict(slug="01-inout-ptr-t-ctor", feature="std::inout_ptr_t::inout_ptr_t (constructor)", paper="P1132R8", page="memory/inout_ptr_t/inout_ptr_t",
      note="constructor adapts Smart& + captures args...; copy ctor explicitly deleted (neither copyable nor movable)",
      code=r'''#include <memory>
#include <cstdio>
#include <type_traits>
static void foreign(int** pp){ delete *pp; *pp = new int(21); }
int main(){
  std::unique_ptr<int> up(new int(7));
  {
    std::inout_ptr_t<std::unique_ptr<int>, int*> a(up);
    static_assert(!std::is_copy_constructible_v<decltype(a)>);
    static_assert(!std::is_move_constructible_v<decltype(a)>);
    int** pp = static_cast<int**>(a);
    printf("%d\n", (int)(*pp != nullptr));
    foreign(pp);
  }
  printf("%d %d\n", (int)(up != nullptr), *up);
}'''),
 dict(slug="02-inout-ptr-t-dtor", feature="std::inout_ptr_t::~inout_ptr_t (destructor)", paper="P1132R8", page="memory/inout_ptr_t/~inout_ptr_t",
      note="destructor stores the modified pointer back into the adapted smart pointer via release()+reset(ptr, args...)",
      code=r'''#include <memory>
#include <cstdio>
static void realloc_int(int** pp){
  int* np = new int(42);
  delete *pp;
  *pp = np;
}
int main(){
  std::unique_ptr<int> up(new int(1));
  { realloc_int(std::inout_ptr(up)); }
  printf("%d %d\n", (int)(up != nullptr), *up);
  int* raw = new int(3);
  { auto t = std::inout_ptr(raw); int** p = static_cast<int**>(t); delete *p; *p = new int(13); }
  printf("%d\n", *raw);
  delete raw;
  std::unique_ptr<int> u2(new int(8));
  { auto t = std::inout_ptr(u2); void** p = static_cast<void**>(t); delete static_cast<int*>(*p); *p = new int(55); }
  printf("%d\n", *u2);
}'''),
 dict(slug="03-inout-ptr-t-operator-ptr", feature="std::inout_ptr_t::operator Pointer* / operator void**", paper="P1132R8", page="memory/inout_ptr_t/operator_ptr",
      note="exposes address of stored Pointer (1) or void* (2); (2) disabled when Pointer is void*",
      code=r'''#include <memory>
#include <cstdio>
#include <type_traits>
int main(){
  std::unique_ptr<int> a(new int(5));
  { auto t = std::inout_ptr(a);
    int** pa = static_cast<int**>(t);
    delete *pa; *pa = new int(8); }
  std::unique_ptr<int> b(new int(1));
  { auto t = std::inout_ptr(b);
    void** vb = static_cast<void**>(t);
    delete static_cast<int*>(*vb); *vb = new int(11); }
  printf("%d %d\n", *a, *b);
  int* raw = new int(3);
  { auto t = std::inout_ptr(raw);
    int** p = static_cast<int**>(t);
    delete *p; *p = new int(4); }
  printf("%d\n", *raw);
  delete raw;
}'''),
 dict(slug="04-allocator-allocate-at-least", feature="std::allocator<T>::allocate_at_least", paper="P0401R6", page="memory/allocator/allocate_at_least",
      note="returns allocation_result<T*>{p, count} with count >= n; count unspecified so only predicate printed",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  auto r = a.allocate_at_least(10);
  printf("%d %d\n", (int)(r.ptr != nullptr), (int)(r.count >= 10));
  for (std::size_t i = 0; i < r.count; ++i) r.ptr[i] = (int)i;
  printf("%d\n", r.ptr[3]);
  a.deallocate(r.ptr, r.count);
}'''),
 dict(slug="05-allocator-allocate", feature="std::allocator<T>::allocate", paper="N/A (C++17/20 form; C++23 constexpr)", page="memory/allocator/allocate",
      note="allocate(n) returns T* (since C++20), starts array lifetime; deallocate(p, n) releases",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  std::allocator<int> a;
  int* p = a.allocate(5);
  p[0] = 1; p[4] = 5;
  printf("%d %d\n", p[0], p[4]);
  a.deallocate(p, 5);
  std::allocator<double> d;
  double* q = d.allocate(2);
  q[0] = 1.5; q[1] = 2.5;
  printf("%.1f\n", q[0] + q[1]);
  d.deallocate(q, 2);
}'''),
 dict(slug="06-generator-promise-type-operator-new", feature="std::generator<T>::promise_type::operator new", paper="P2502R2/P2787R0", page="coroutine/generator/promise_type/operator_new",
      note="allocates coroutine state via default/user-provided allocator; coroutine creation + direct call of operator new(size_t)",
      code=r'''#include <generator>
#include <coroutine>
#include <new>
#include <cstdio>
static std::generator<int> gen(){ co_yield 1; co_yield 2; }
int main(){
  int s = 0;
  for (int v : gen()) s += v;
  printf("%d\n", s);
  using P = std::generator<int>::promise_type;
  void* p = P::operator new(64);
  printf("%d\n", (int)(p != nullptr));
  P::operator delete(p, 64);
}'''),
 dict(slug="07-generator-promise-type-operator-delete", feature="std::generator<T>::promise_type::operator delete", paper="P2502R2/P2787R0", page="coroutine/generator/promise_type/operator_delete",
      note="deallocates coroutine state memory using allocator equal to the one used by operator new; counting allocator observes the allocate/deallocate pair",
      code=r'''#include <generator>
#include <memory>
#include <cstdio>
static int allocs = 0, deallocs = 0;
template <class T> struct CA : std::allocator<T> {
  using std::allocator<T>::allocator;
  T* allocate(std::size_t n){ allocs++; return std::allocator<T>::allocate(n); }
  void deallocate(T* p, std::size_t n) noexcept { deallocs++; std::allocator<T>::deallocate(p, n); }
};
static std::generator<int, void, CA<std::byte>> gen(){ co_yield 7; }
int main(){
  int s = 0;
  for (int v : gen()) s += v;
  printf("%d %d %d\n", s, allocs, deallocs);
}'''),
 dict(slug="08-allocator-traits-allocate", feature="std::allocator_traits<Alloc>::allocate", paper="N/A (C++11, constexpr since C++20)", page="memory/allocator_traits/allocate",
      note="allocate(a, n) forwards to a.allocate(n); deallocate(a, p, n) forwards to a.deallocate(p, n)",
      code=r'''#include <memory>
#include <cstdio>
int main(){
  using T = std::allocator_traits<std::allocator<int>>;
  std::allocator<int> a;
  int* p = T::allocate(a, 4);
  p[0] = 9; p[3] = 4;
  printf("%d %d\n", p[0], p[3]);
  T::deallocate(a, p, 4);
  using S = std::allocator_traits<std::allocator<int>>::size_type;
  printf("%d\n", (int)(sizeof(S) == sizeof(std::size_t)));
}'''),
 dict(slug="09-suspend-always", feature="std::suspend_always", paper="N/A (C++20)", page="coroutine/suspend_always",
      note="await_ready()==false, await_suspend/await_resume no-ops (constexpr, noexcept)",
      code=r'''#include <coroutine>
#include <cstdio>
struct Runner {
  struct promise_type {
    Runner get_return_object(){ return Runner{std::coroutine_handle<promise_type>::from_promise(*this)}; }
    std::suspend_always initial_suspend() noexcept { return {}; }
    std::suspend_always final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {}
  };
  std::coroutine_handle<promise_type> h;
  explicit Runner(std::coroutine_handle<promise_type> x) : h(x) {}
  Runner(Runner&& o) noexcept : h(o.h) { o.h = {}; }
  ~Runner() { if (h) h.destroy(); }
};
static Runner f(int& hit){ co_await std::suspend_always{}; hit++; }
int main(){
  constexpr std::suspend_always s{};
  static_assert(!s.await_ready());
  static_assert(noexcept(s.await_suspend(std::coroutine_handle<>{})));
  static_assert(noexcept(s.await_resume()));
  int hit = 0;
  { Runner r = f(hit); printf("%d\n", hit); r.h.resume(); printf("%d %d\n", hit, (int)r.h.done()); }
}'''),
 dict(slug="10-ranges-generator", feature="std::ranges (Range generators): std::generator", paper="P2502R2", page="coroutine/generator",
      note="Range generators section of the cpp/ranges page: std::generator synchronous coroutine generator (also yields references)",
      code=r'''#include <generator>
#include <ranges>
#include <vector>
#include <cstdio>
static std::generator<int> nums(){ co_yield 1; co_yield 2; co_yield 3; }
static std::generator<int&> refs(std::vector<int>& v){ for (auto& x : v) co_yield x; }
int main(){
  int s = 0;
  for (int v : nums()) s += v;
  std::vector<int> v{10, 20};
  for (int& x : refs(v)) x += 1;
  printf("%d %d %d %d\n", s, v[0], v[1], (int)std::ranges::input_range<decltype(nums())>);
}'''),
 dict(slug="11-ranges-helper-items-movable-box", feature="std::ranges Helper items: movable-box (copyable-box until C++23)", paper="N/A (C++23 exposition-only helper)", page="ranges/copyable_wrapper",
      note="C++23 movable-box relaxes copyable-box to move-only invocable objects stored by adaptors (views::transform with move-only callable)",
      code=r'''#include <ranges>
#include <memory>
#include <vector>
#include <cstdio>
struct Mo {
  std::unique_ptr<int> p;
  Mo() : p(new int(10)) {}
  Mo(Mo&&) = default;
  Mo& operator=(Mo&&) = default;
  int operator()(int x) const { return x + *p; }
};
int main(){
  std::vector<int> v{1, 2, 3};
  auto r = v | std::views::transform(Mo{});
  int s = 0;
  for (int x : r) s += x;
  printf("%d\n", s);
}'''),
 dict(slug="12-ranges-from-range-tag", feature="std::ranges (Range conversions): std::from_range_t / std::from_range", paper="P1206R7", page="ranges/from_range",
      note="from_range_t disambiguation tag + inline constexpr from_range used by container range constructors",
      code=r'''#include <ranges>
#include <vector>
#include <list>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::vector<int> v(std::from_range, src);
  std::vector<int> w(std::from_range, src, std::allocator<int>{});
  std::list<int> l(std::from_range, src);
  printf("%zu %zu %d %d\n", v.size(), l.size(), v[2], (int)(v == w));
}'''),
 dict(slug="13-vector-ctor", feature="std::vector::vector (constructor, from_range C++23)", paper="P1206R7", page="container/vector/vector",
      note="C++23 from_range constructor: vector(from_range_t, R&&, const Allocator& = Allocator())",
      code=r'''#include <vector>
#include <list>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3, 4};
  std::vector<int> a(std::from_range, src);
  std::list<int> l{5, 6};
  std::vector<int> b(std::from_range, l, std::allocator<int>{});
  std::vector<int> c(std::from_range, std::views::iota(1, 5));
  int s = 0; for (int x : c) s += x;
  printf("%zu %d %zu %d\n", a.size(), a[3], b.size(), s);
}'''),
 dict(slug="14-deque-ctor", feature="std::deque::deque (constructor, from_range C++23)", paper="P1206R7", page="container/deque/deque",
      note="C++23 from_range constructor: deque(from_range_t, R&&, const Allocator& = Allocator())",
      code=r'''#include <deque>
#include <list>
#include <ranges>
#include <cstdio>
int main(){
  std::deque<int> src{1, 2, 3};
  std::deque<int> a(std::from_range, src);
  std::list<int> l{7, 8};
  std::deque<int> b(std::from_range, l, std::allocator<int>{});
  std::deque<int> c(std::from_range, std::views::iota(1, 4));
  printf("%zu %d %zu %zu\n", a.size(), a[2], b.size(), c.size());
}'''),
 dict(slug="15-forward-list-ctor", feature="std::forward_list::forward_list (constructor, from_range C++23)", paper="P1206R7", page="container/forward_list/forward_list",
      note="C++23 from_range constructor: forward_list(from_range_t, R&&, const Allocator& = Allocator())",
      code=r'''#include <forward_list>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::forward_list<int> a(std::from_range, src);
  std::vector<int> v{4, 5};
  std::forward_list<int> b(std::from_range, v, std::allocator<int>{});
  int first = *a.begin();
  int s = 0; for (int x : a) s += x;
  printf("%d %d %zu\n", first, s, (std::size_t)(b.begin() != b.end() ? 1 : 0));
}'''),
 dict(slug="16-list-ctor", feature="std::list::list (constructor, from_range C++23)", paper="P1206R7", page="container/list/list",
      note="C++23 from_range constructor: list(from_range_t, R&&, const Allocator& = Allocator())",
      code=r'''#include <list>
#include <vector>
#include <ranges>
#include <cstdio>
int main(){
  std::vector<int> src{1, 2, 3};
  std::list<int> a(std::from_range, src);
  std::list<int> b(std::from_range, src, std::allocator<int>{});
  std::list<int> c(std::from_range, std::views::iota(1, 3));
  auto it = a.begin(); ++it;
  printf("%zu %d %zu\n", a.size(), *it, b.size() + c.size());
}'''),
 dict(slug="17-set-ctor", feature="std::set::set (constructor, from_range C++23)", paper="P1206R7", page="container/set/set",
      note="C++23 from_range constructor: set(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator())",
      code=r'''#include <set>
#include <vector>
#include <ranges>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{3, 1, 2, 2};
  std::set<int> a(std::from_range, src);
  std::set<int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::set<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  printf("%zu %d %d %zu\n", a.size(), *a.begin(), *b.begin(), c.size());
}'''),
 dict(slug="18-map-ctor", feature="std::map::map (constructor, from_range C++23)", paper="P1206R7", page="container/map/map",
      note="C++23 from_range constructor: map(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator())",
      code=r'''#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{2, 20}, {1, 10}, {2, 99}};
  std::map<int, int> a(std::from_range, src);
  std::map<int, int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::map<int, int> c(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  std::map<int, int> d(std::from_range, src, std::allocator<std::pair<const int, int>>{});
  printf("%zu %d %d %d %zu %zu\n", a.size(), a.at(1), a.at(2), b.begin()->first, c.size(), d.size());
}'''),
 dict(slug="19-multiset-ctor", feature="std::multiset::multiset (constructor, from_range C++23)", paper="P1206R7", page="container/multiset/multiset",
      note="C++23 from_range constructor: multiset(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator()) keeps duplicates",
      code=r'''#include <set>
#include <vector>
#include <functional>
#include <cstdio>
int main(){
  std::vector<int> src{2, 1, 2, 2};
  std::multiset<int> a(std::from_range, src);
  std::multiset<int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::multiset<int> c(std::from_range, src, std::less<int>{}, std::allocator<int>{});
  printf("%zu %d %d %zu\n", a.size(), *a.begin(), *b.begin(), c.size());
  printf("%d\n", (int)a.count(2));
}'''),
 dict(slug="20-multimap-ctor", feature="std::multimap::multimap (constructor, from_range C++23)", paper="P1206R7", page="container/multimap/multimap",
      note="C++23 from_range constructor: multimap(from_range_t, R&&, const Compare& = Compare(), const Allocator& = Allocator()) keeps duplicate keys",
      code=r'''#include <map>
#include <vector>
#include <utility>
#include <functional>
#include <cstdio>
int main(){
  std::vector<std::pair<int, int>> src{{2, 20}, {1, 10}, {2, 21}};
  std::multimap<int, int> a(std::from_range, src);
  std::multimap<int, int, std::greater<int>> b(std::from_range, src, std::greater<int>{});
  std::multimap<int, int> c(std::from_range, src, std::less<int>{}, std::allocator<std::pair<const int, int>>{});
  printf("%zu %zu %d %zu\n", a.size(), a.count(2), b.begin()->first, c.size());
}'''),
]
