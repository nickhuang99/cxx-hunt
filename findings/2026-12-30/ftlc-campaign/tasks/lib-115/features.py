STD = "c++23"
FEATURES = [
 dict(slug="01-bci-common-type", feature="std::common_type<std::basic_const_iterator>", paper="P2278R4 (C++23)", page="iterator/basic const iterator/common type",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ using C = std::common_type_t<std::basic_const_iterator<int*>, int*>;
  std::printf("%d\n", (int)std::is_same_v<C, std::basic_const_iterator<int*>>); }'''),
 dict(slug="02-bci-common-type-dup", feature="std::common_type<std::basic_const_iterator> (dup page)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/common type",
      note="duplicate page within batch — aspect: common_with concept check",
      code=r'''#include <iterator>
#include <cstdio>
#include <concepts>
int main(){ std::printf("%d\n", (int)std::common_with<std::basic_const_iterator<int*>, int*>); }'''),
 dict(slug="03-bci-iter-move", feature="iter_move(std::basic_const_iterator<Iter>)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/iter move",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; std::basic_const_iterator<int*> it(a);
  std::printf("%d\n", std::ranges::iter_move(it)); }'''),
 dict(slug="04-bci-iter-move-dup", feature="iter_move(std::basic_const_iterator<Iter>) (dup page)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/iter move",
      note="duplicate page within batch — aspect: iter_move type is const T&&",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; int x=5;
  std::printf("%d\n", (int)std::same_as<decltype(std::ranges::iter_move(std::basic_const_iterator<int*>(a))), const int&&>); }'''),
 dict(slug="05-bci-operator-arith2", feature="operator+, operator-(std::basic_const_iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/operator arith2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> it(a);
  auto p = it + 3; std::printf("%d %ld\n", *p, (long)(p - it)); }'''),
 dict(slug="06-bci-operator-arith2-dup", feature="operator+(difference_type, basic_const_iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/operator arith2",
      note="duplicate page within batch — aspect: n + it and it - n forms",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> it(a+1);
  std::printf("%d %d\n", *(2 + it), *(it - 1)); }'''),
 dict(slug="07-bci-operator-cmp2", feature="operator<,<=,>,>= (std::basic_const_iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/operator cmp2",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> x(a), y(a+2);
  std::printf("%d %d %d %d\n", (int)(x<y), (int)(x<=y), (int)(y>x), (int)(y>=x)); }'''),
 dict(slug="08-bci-operator-cmp2-dup", feature="operator< mixed with base iterator", paper="P2278R4 (C++23)", page="iterator/basic const iterator/operator cmp2",
      note="duplicate page within batch — aspect: mixed comparison basic_const_iterator vs int*",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> x(a+1);
  std::printf("%d %d\n", (int)(x < a+2), (int)(a+0 < x)); }'''),
 dict(slug="09-bci-operator-minus", feature="operator-(std::basic_const_iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator/operator-",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[5]{1,2,3,4,5}; std::basic_const_iterator<int*> b(a+1), e(a+4);
  std::printf("%ld %d\n", (long)(e - b), *(e - 2)); }'''),
 dict(slug="10-const-iterator", feature="std::const_iterator alias", paper="P2278R4 (C++23)", page="iterator/const iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; std::const_iterator<int*> it(a);
  std::printf("%d %d\n", *it, (int)std::is_same_v<std::const_iterator<int*>, std::basic_const_iterator<int*>>); }'''),
 dict(slug="11-const-sentinel", feature="std::const_sentinel", paper="P2278R4 (C++23)", page="iterator/const sentinel",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ using S = std::const_sentinel<int*>;
  std::printf("%d %d\n", (int)std::is_same_v<S, std::basic_const_iterator<int*>>, (int)std::is_same_v<std::const_sentinel<int*>, int*>); }'''),
 dict(slug="12-make-const-iterator", feature="std::make_const_iterator", paper="P2278R4 (C++23)", page="iterator/make const iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; auto ci = std::make_const_iterator(a);
  std::printf("%d %d\n", *ci, (int)std::is_same_v<decltype(ci), std::const_iterator<int*>>); }'''),
 dict(slug="13-make-const-sentinel", feature="std::make_const_sentinel", paper="P2278R4 (C++23)", page="iterator/make const sentinel",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{1,2}; auto cs = std::make_const_sentinel(a+2);
  std::printf("%d\n", (int)std::is_same_v<decltype(cs), std::const_iterator<int*>>); }'''),
 dict(slug="14-allocation-result", feature="std::allocation_result", paper="P0401R6 (C++23)", page="memory/allocation result",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocation_result<int*> r{nullptr, 8};
  std::printf("%d %zu\n", (int)(r.ptr==nullptr), r.count); }'''),
 dict(slug="15-allocator-traits", feature="std::allocator_traits", paper="N3337 (C++11)", page="memory/allocator traits",
      code=r'''#include <memory>
#include <cstdio>
int main(){ using T = std::allocator_traits<std::allocator<int>>;
  auto a = std::allocator<int>{}; int* p = T::allocate(a, 3);
  T::construct(a, p, 42); std::printf("%d %d\n", *p, (int)std::is_same_v<T::value_type,int>); T::deallocate(a, p, 3); }'''),
 dict(slug="16-allocator-traits-allocate", feature="std::allocator_traits<Alloc>::allocate", paper="C++11", page="memory/allocator traits/allocate",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  int* p = T::allocate(a, 4); p[0]=1; p[3]=4;
  std::printf("%d %d\n", p[0], p[3]); T::deallocate(a, p, 4); }'''),
 dict(slug="17-allocator-traits-allocate-at-least", feature="std::allocator_traits<Alloc>::allocate_at_least", paper="P0401R6 (C++23)", page="memory/allocator traits/allocate at least",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  auto r = T::allocate_at_least(a, 4);
  std::printf("%d %zu\n", (int)(r.ptr!=nullptr), r.count); std::allocator_traits<std::allocator<int>>::deallocate(a, r.ptr, r.count); }'''),
 dict(slug="18-allocator-traits-allocate-at-least-dup", feature="std::allocator_traits<Alloc>::allocate_at_least (dup page)", paper="P0401R6 (C++23)", page="memory/allocator traits/allocate at least",
      note="duplicate page within batch — aspect: allocate_at_least on vector flush / value check",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; using T = std::allocator_traits<std::allocator<int>>;
  auto r = T::allocate_at_least(a, 1); r.ptr[0] = 5;
  std::printf("%d %d\n", r.ptr[0], (int)(r.count >= 1));
  T::deallocate(a, r.ptr, r.count); }'''),
 dict(slug="19-allocator-allocate", feature="std::allocator<T>::allocate", paper="N3337 (C++11)", page="memory/allocator/allocate",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; int* p = a.allocate(2); p[1]=7;
  std::printf("%d\n", p[1]); a.deallocate(p, 2); }'''),
 dict(slug="20-allocator-allocate-at-least", feature="std::allocator<T>::allocate_at_least", paper="P0401R6 (C++23)", page="memory/allocator/allocate at least",
      code=r'''#include <memory>
#include <cstdio>
int main(){ std::allocator<int> a; auto r = a.allocate_at_least(3); r.ptr[2]=9;
  std::printf("%d %zu\n", r.ptr[2], r.count); a.deallocate(r.ptr, r.count); }'''),
]
