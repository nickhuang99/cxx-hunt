STD = "c++23"
FEATURES = [
 dict(slug="01-enumerate-iter-arith2", feature="operator+,-(ranges::enumerate_view::iterator)", paper="P2164R9 (C++23)", page="ranges/enumerate view/iterator/operator arith2",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20,30,40}; auto ev = std::views::enumerate(v);
  auto it = ev.begin();
  auto it2 = it + 2;
  std::printf("%d %d %ld\n", (int)std::get<0>(*it2), std::get<1>(*it2), (long)(it2 - it)); }'''),
 dict(slug="02-enumerate-iter-operator-at", feature="enumerate_view::iterator::operator[]", paper="P2164R9 (C++23)", page="ranges/enumerate view/iterator/operator at",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{10,20,30}; auto ev = std::views::enumerate(v);
  std::printf("%d %d\n", (int)std::get<0>(ev.begin()[2]), std::get<1>(ev.begin()[1])); }'''),
 dict(slug="03-enumerate-iter-operator-cmp", feature="operator==,<=>(enumerate_view::iterator)", paper="P2164R9 (C++23)", page="ranges/enumerate view/iterator/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto ev = std::views::enumerate(v);
  auto a = ev.begin(), b = ev.begin();
  ++b;
  std::printf("%d %d %d\n", (int)(a==b), (int)(a!=b), (int)((a<=>b)<0)); }'''),
 dict(slug="04-enumerate-iter-operator-star", feature="enumerate_view::iterator::operator*", paper="P2164R9 (C++23)", page="ranges/enumerate view/iterator/operator_star_",
      page_missing=False,
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{7,8}; auto ev = std::views::enumerate(v);
  auto t = *ev.begin();
  std::printf("%d %d\n", (int)std::get<0>(t), std::get<1>(t)); }'''),
 dict(slug="05-enumerate-sentinel-cmp", feature="operator==(enumerate_view::iterator, sentinel)", paper="P2164R9 (C++23)", page="ranges/enumerate view/sentinel/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto ev = std::views::enumerate(v);
  int n = 0; for (auto it = ev.begin(); it != ev.end(); ++it) ++n;
  std::printf("%d\n", n); }'''),
 dict(slug="06-enumerate-sentinel-operator-minus", feature="operator-(enumerate_view::sentinel)", paper="P2164R9 (C++23)", page="ranges/enumerate view/sentinel/operator-",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto ev = std::views::enumerate(v);
  std::printf("%ld %ld\n", (long)(ev.end() - ev.begin()), (long)(ev.begin() - ev.end())); }'''),
 dict(slug="07-join-with-iterator", feature="std::ranges::join_with_view<V,Pattern>::iterator", paper="P2328R1 (C++23)", page="ranges/join with view/iterator",
      code=r'''#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::string> v{"ab","cd"};
  auto j = std::views::join_with(v, '-');
  std::string s; for (char c : j) s += c;
  std::printf("%s\n", s.c_str()); }'''),
 dict(slug="08-join-with-sentinel-ctor", feature="join_with_view::sentinel<Const>::sentinel", paper="P2328R1 (C++23)", page="ranges/join with view/sentinel/sentinel",
      code=r'''#include <ranges>
#include <vector>
#include <string>
#include <cstdio>
int main(){ std::vector<std::string> v{"mn"};
  auto j = std::views::join_with(v, ',');
  auto s = j.end();
  int n=0; for (auto it = j.begin(); it != s; ++it) ++n;
  std::printf("%d\n", n); }'''),
 dict(slug="09-slide-view-operator-at", feature="slide_view::iterator::operator[]", paper="P2443R1 (C++23)", page="ranges/slide view/iterator/operator at",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto s = std::views::slide(v, 2);
  auto it = s.begin();
  auto w = it[1];
  std::printf("%zu %d %d\n", w.size(), w[0], w[1]); }'''),
 dict(slug="10-slide-view-operator-star", feature="slide_view::iterator::operator*", paper="P2443R1 (C++23)", page="ranges/slide view/iterator/operator_star_",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3}; auto s = std::views::slide(v, 2);
  auto w = *s.begin();
  std::printf("%zu %d %d\n", w.size(), w[0], w[1]); }'''),
 dict(slug="11-stride-iter-move", feature="iter_move(ranges::stride_view::iterator)", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/iter move",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin();
  std::printf("%d %d\n", *it, std::ranges::iter_move(it)); }'''),
 dict(slug="12-stride-iter-swap", feature="iter_swap(ranges::stride_view::iterator)", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/iter swap",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin();
  std::ranges::iter_swap(it, it + 1);
  std::printf("%d %d %d\n", v[0], v[2], v[1]); }'''),
 dict(slug="13-stride-iter-arith2", feature="operator+,-(stride_view::iterator)", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/operator arith2",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto it = s.begin() + 2;
  std::printf("%d %ld\n", *it, (long)((s.begin() + 3) - s.begin())); }'''),
 dict(slug="14-stride-iter-operator-at", feature="stride_view::iterator::operator[]", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/operator at",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  std::printf("%d %d\n", s.begin()[0], s.begin()[2]); }'''),
 dict(slug="15-stride-iter-operator-cmp", feature="operator==,<,>,<=,>=,<=>(stride_view::iterator)", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{0,1,2,3,4,5}; auto s = std::views::stride(v, 2);
  auto a = s.begin(), b = s.begin() + 1;
  std::printf("%d %d %d\n", (int)(a<b), (int)(b>a), (int)((a<=>b)<0)); }'''),
 dict(slug="16-stride-iter-operator-star", feature="stride_view::iterator::operator*", paper="P1899R3 (C++23)", page="ranges/stride view/iterator/operator_star_",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{9,8,7,6}; auto s = std::views::stride(v, 2);
  auto it = s.begin(); ++it;
  std::printf("%d\n", *it); }'''),
 dict(slug="17-zip-transform-iter-arith2", feature="operator+,-(zip_transform_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip transform view/iterator/operator arith2",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{10,20,30};
  auto z = std::views::zip_transform([](int x,int y){ return x+y; }, a, b);
  auto it = z.begin() + 1;
  std::printf("%d %ld\n", *it, (long)((z.begin()+2) - z.begin())); }'''),
 dict(slug="18-zip-transform-iter-cmp", feature="operator==,<=>(zip_transform_view::iterator)", paper="P2321R2 (C++23)", page="ranges/zip transform view/iterator/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3}, b{10,20,30};
  auto z = std::views::zip_transform([](int x,int y){ return x*y; }, a, b);
  auto p = z.begin(), q = z.begin() + 1;
  std::printf("%d %d %d\n", (int)(p==p), (int)(p!=q), (int)((p<=>q)<0)); }'''),
 dict(slug="19-zip-transform-sentinel-cmp", feature="operator==(zip_transform_view::sentinel)", paper="P2321R2 (C++23)", page="ranges/zip transform view/sentinel/operator cmp",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3,4};
  auto z = std::views::zip_transform([](int x,int y){ return x+y; }, a, b);
  int n=0; for (auto it = z.begin(); it != z.end(); ++it) ++n;
  std::printf("%d\n", n); }'''),
 dict(slug="20-zip-transform-sentinel-minus", feature="operator-(zip_transform_view::sentinel)", paper="P2321R2 (C++23)", page="ranges/zip transform view/sentinel/operator-",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3,4}, b{1,1,1,1};
  auto z = std::views::zip_transform([](int x,int y){ return x - y; }, a, b);
  std::printf("%ld %ld\n", (long)(z.end() - z.begin()), (long)(z.begin() - z.end())); }'''),
]
