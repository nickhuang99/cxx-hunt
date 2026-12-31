STD = "c++23"
FEATURES = [
 dict(slug="01-allocator-allocate-at-least", feature="std::allocator<T>::allocate_at_least (dup page)", paper="P0401R6 (C++23)", page="memory/allocator/allocate at least",
      note="duplicate page within batch — aspect: allocate_at_least count >= n",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<double> a; auto r = a.allocate_at_least(5);
  std::printf("%d %d\n", (int)(r.ptr!=nullptr), (int)(r.count>=5)); a.deallocate(r.ptr, r.count); }'''),
 dict(slug="02-default-delete", feature="std::default_delete", paper="N3337 (C++11)", page="memory/default delete",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::default_delete<int> d; int* p = new int(7); d(p);
  std::unique_ptr<int> u(new int(3)); std::printf("%d\n", *u); }'''),
 dict(slug="03-inout-ptr-t", feature="std::inout_ptr_t", paper="P1132R8 (C++23)", page="memory/inout ptr t",
      code=r'''#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(11); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(4);
  { auto ip = std::inout_ptr(u); reset(ip); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="04-inout-ptr-fn", feature="std::inout_ptr (factory)", paper="P1132R8 (C++23)", page="memory/inout ptr t/inout ptr",
      code=r'''#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(9); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(1);
  { auto ip = std::inout_ptr(u); static_cast<void*>(ip); reset(static_cast<int**>(ip)); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="05-inout-ptr-t-ctor", feature="std::inout_ptr_t<Smart,Pointer,Args...>::inout_ptr_t", paper="P1132R8 (C++23)", page="memory/inout ptr t/inout ptr t",
      code=r'''#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(3); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(2);
  { std::inout_ptr_t<std::unique_ptr<int>, int*> ip(u); reset(static_cast<int**>(ip)); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="06-inout-ptr-operator-ptr", feature="std::inout_ptr_t::operator Pointer* / void**", paper="P1132R8 (C++23)", page="memory/inout ptr t/operator ptr",
      code=r'''#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(11); }
int main(){ std::unique_ptr<int> u; {
    auto ip = std::inout_ptr(u);
    reset(static_cast<int**>(ip)); 
  }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="07-inout-ptr-dtor", feature="std::inout_ptr_t::~inout_ptr_t", paper="P1132R8 (C++23)", page="memory/inout ptr t/~inout ptr t",
      code=r'''#include <memory>
#include <cstdio>
void reset(int** pp){ *pp = new int(7); }
int main(){ std::unique_ptr<int> u = std::make_unique<int>(1);
  { auto ip = std::inout_ptr(u); reset(static_cast<int**>(ip)); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="08-operator-new", feature="operator new / operator new[]", paper="N3337 (C++11)", page="memory/new/operator new",
      code=r'''#include <new>
#include <cstdio>
int main(){ void* p = ::operator new(16); int* q = static_cast<int*>(p); *q = 5;
  int* arr = new int[3]; arr[2] = 6;
  std::printf("%d %d %d\n", *q, arr[2], (int)(p!=nullptr));
  ::operator delete(p); delete[] arr; }'''),
 dict(slug="09-out-ptr-t", feature="std::out_ptr_t", paper="P1132R8 (C++23)", page="memory/out ptr t",
      code=r'''#include <memory>
#include <cstdio>
void alloc(int** pp){ *pp = new int(21); }
int main(){ std::unique_ptr<int> u; {
    auto op = std::out_ptr(u); alloc(static_cast<int**>(op));
  }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="10-out-ptr-operator-ptr", feature="std::out_ptr_t::operator Pointer* / void**", paper="P1132R8 (C++23)", page="memory/out ptr t/operator ptr",
      code=r'''#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(33); }
int main(){ std::unique_ptr<int> u; { auto op = std::out_ptr(u); make(static_cast<int**>(op)); }
  std::printf("%d %d\n", u ? *u : -1, (int)(u!=nullptr)); }'''),
 dict(slug="11-out-ptr-fn", feature="std::out_ptr (factory)", paper="P1132R8 (C++23)", page="memory/out ptr t/out ptr",
      code=r'''#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(44); }
int main(){ std::unique_ptr<int> u;
  { auto op = std::out_ptr(u); make(static_cast<int**>(op)); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="12-out-ptr-t-ctor", feature="std::out_ptr_t<Smart,Pointer,Args...>::out_ptr_t", paper="P1132R8 (C++23)", page="memory/out ptr t/out ptr t",
      code=r'''#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(2); }
int main(){ std::unique_ptr<int> u;
  { std::out_ptr_t<std::unique_ptr<int>, int*> op(u); make(static_cast<int**>(op)); }
  std::printf("%d\n", u ? *u : 0); }'''),
 dict(slug="13-out-ptr-dtor", feature="std::out_ptr_t::~out_ptr_t", paper="P1132R8 (C++23)", page="memory/out ptr t/~out ptr t",
      code=r'''#include <memory>
#include <cstdio>
void make(int** pp){ *pp = new int(55); }
int main(){ std::unique_ptr<int> u;
  { auto op = std::out_ptr(u); make(static_cast<int**>(op)); }
  std::printf("%d\n", u ? *u : -1); }'''),
 dict(slug="14-start-lifetime-as", feature="std::start_lifetime_as, std::start_lifetime_as_array", paper="P2590R2 (C++23)", page="memory/start lifetime as",
      code=r'''#include <memory>
#include <cstdio>
#include <cstddef>
struct X { int a; short b; };
int main(){ alignas(X) unsigned char buf[sizeof(X)]{};
  X* x = std::start_lifetime_as<X>(buf); x->a = 5; x->b = 2;
  int* arr = std::start_lifetime_as_array<int>(buf, 2);
  std::printf("%d %d %d\n", x->a, x->b, (int)(arr!=nullptr)); }'''),
 dict(slug="15-named-req", feature="Named Requirements", paper="N3337 (C++11)", page="named req",
      code=r'''#include <cstdio>
#include <iterator>
#include <vector>
#include <algorithm>
int main(){ std::vector<int> v{3,1,2}; std::sort(v.begin(), v.end());
  std::printf("%d %d %zu\n", v.front(), v.back(), v.size()); }'''),
 dict(slug="16-named-req-AccessorPolicy", feature="C++ named requirements: AccessorPolicy", paper="P0009R18 (C++23)", page="named req/AccessorPolicy",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ int data[4]{0,1,2,3};
  using A = std::default_accessor<int>;
  using M = std::mdspan<int, std::dextents<int,1>, std::layout_right, A>;
  M m(data, 4); A acc;
  std::printf("%d %d %d\n", m[1], m[3], acc.access(data, 2)); }'''),
 dict(slug="17-named-req-LayoutMapping", feature="C++ named requirements: LayoutMapping", paper="P0009R18 (C++23)", page="named req/LayoutMapping",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ using L = std::layout_right::mapping<std::dextents<int,2>>;
  L m(std::dextents<int,2>(2,3));
  std::printf("%zu %zu %d\n", m.extents().extent(0), m.extents().extent(1), (int)m(1,2)); }'''),
 dict(slug="18-named-req-LayoutMappingPolicy", feature="C++ named requirements: LayoutMappingPolicy", paper="P0009R18 (C++23)", page="named req/LayoutMappingPolicy",
      code=r'''#include <mdspan>
#include <cstdio>
int main(){ using L = std::layout_left::mapping<std::dextents<int,2>>;
  L l(std::extents<int,2,3>{});
  std::printf("%d %d\n", (int)l(0,1), (int)l(1,0)); }'''),
 dict(slug="19-preprocessor", feature="Preprocessor directives page", paper="N3337 (C++11)", page="preprocessor",
      code=r'''#include <cstdio>
#define CAT(a,b) a##b
#define STR(x) #x
int main(){ int ab = 3;
  std::printf("%d %s %ld\n", CAT(a,b), STR(x), (long)(2*3)); }'''),
 dict(slug="20-enumerate-iter-move", feature="iter_move(ranges::enumerate_view::iterator)", paper="P2164R9 (C++23)", page="ranges/enumerate view/iterator/iter move",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20}; auto ev = std::views::enumerate(v);
  auto it = ev.begin();
  auto r = std::ranges::iter_move(it);
  std::printf("%d %d\n", (int)std::get<0>(r), std::get<1>(r)); }'''),
]
