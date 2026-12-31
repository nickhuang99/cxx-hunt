STD = "c++23"
FEATURES = [
 dict(slug="01-ospanstream-span", feature="std::basic_ospanstream::span", paper="P0448R4 (C++23)", page="io/basic ospanstream/span",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[16]{}; std::ospanstream a(buf); a << "hello";
  auto sp = a.span(); std::printf("%zu %d\n", sp.size(), (int)(sp.data()==buf)); }'''),
 dict(slug="02-ospanstream-swap", feature="std::basic_ospanstream::swap", paper="P0448R4 (C++23)", page="io/basic ospanstream/swap",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "aa"; b << "bb";
  a.swap(b);
  std::printf("%c %c\n", b1[1], b2[1]); }'''),
 dict(slug="03-ospanstream-swap2", feature="std::swap(std::basic_ospanstream)", paper="P0448R4 (C++23)", page="io/basic ospanstream/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "aa"; b << "bb";
  using std::swap; swap(a, b);
  std::printf("%c %c\n", b1[1], b2[1]); }'''),
 dict(slug="04-ospanstream-swap2-dup", feature="std::swap(std::basic_ospanstream) (dup page)", paper="P0448R4 (C++23)", page="io/basic ospanstream/swap2",
      note="duplicate page within batch (same as 03) — aspect: ADL swap + noexcept",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::ospanstream a(b1), b(b2);
  a << "xx"; b << "yy";
  swap(a, b);            // ADL
  std::printf("%c %c\n", b1[1], b2[1]); }'''),
 dict(slug="05-ostream-operator-ltlt2", feature="operator<<(std::basic_ostream) rvalue overload", paper="P0408R7 (C++20)", page="io/basic ostream/operator ltlt2",
      code=r'''#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::ostringstream o; std::string s = "x";
  o << "a" << 1; std::string r = o.str();
  std::ostringstream o2; o2 << std::move(s); std::printf("%s|%s\n", r.c_str(), o2.str().c_str()); }'''),
 dict(slug="06-spanbuf-seekoff", feature="std::basic_spanbuf::seekoff", paper="P0448R4 (C++23)", page="io/basic spanbuf/seekoff",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb{std::span<char>(buf)}; sb.sputn("abcdef", 6);
  auto p = sb.pubseekoff(2, std::ios_base::beg, std::ios_base::in);
  std::printf("%d %d\n", (int)p, (int)sb.sbumpc()); }'''),
 dict(slug="07-spanbuf-seekpos", feature="std::basic_spanbuf::seekpos", paper="P0448R4 (C++23)", page="io/basic spanbuf/seekpos",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb{std::span<char>(buf)}; sb.sputn("abcdef", 6);
  auto p = sb.pubseekpos(3, std::ios_base::in);
  std::printf("%d %d\n", (int)p, (int)sb.sgetc()); }'''),
 dict(slug="08-spanbuf-setbuf", feature="std::basic_spanbuf::setbuf", paper="P0448R4 (C++23)", page="io/basic spanbuf/setbuf",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char buf[32]{}; std::spanbuf sb; sb.sputn("xy",2);
  auto* r = sb.pubsetbuf(buf, 32);
  std::printf("%d %d\n", (int)(r!=nullptr), (int)(sb.pubseekoff(0,std::ios_base::cur)>=0)); }'''),
 dict(slug="09-spanbuf-span", feature="std::basic_spanbuf::span", paper="P0448R4 (C++23)", page="io/basic spanbuf/span",
      code=r'''#include <spanstream>
#include <cstdio>
#include <span>
int main(){ std::span<char> sp; char buf[8]{};
  std::spanbuf a; std::spanbuf b{std::span<char>(buf)}; char buf2[8]{}; std::spanbuf c{std::span<char>(buf2), std::ios_base::out};
  std::printf("%zu %zu %zu\n", a.span().size(), b.span().size(), c.span().size()); }'''),
 dict(slug="10-spanbuf-swap", feature="std::basic_spanbuf::swap", paper="P0448R4 (C++23)", page="io/basic spanbuf/swap",
      code=r'''#include <spanstream>
#include <cstdio>
int main(){ char b1[8]{}, b2[8]{}; std::spanbuf a{std::span<char>(b1)}, b{std::span<char>(b2)};
  a.sputn("ab",2); b.swap(a);
  std::printf("%d %d\n", (int)(b.span().data()==b1), (int)(a.span().data()==b2)); }'''),
 dict(slug="11-spanbuf-swap2", feature="std::swap(std::basic_spanbuf)", paper="P0448R4 (C++23)", page="io/basic spanbuf/swap2",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::spanbuf a{std::span<char>(b1)}, b{std::span<char>(b2)};
  swap(a, b);
  std::printf("%d %d\n", (int)(a.span().data()==b2), (int)(b.span().data()==b1)); }'''),
 dict(slug="12-spanbuf-swap2-dup", feature="std::swap(std::basic_spanbuf) (dup page)", paper="P0448R4 (C++23)", page="io/basic spanbuf/swap2",
      note="duplicate page within batch (same as 11) — aspect: noexcept of swap",
      code=r'''#include <spanstream>
#include <cstdio>
#include <utility>
int main(){ char b1[8]{}, b2[8]{}; std::spanbuf a{std::span<char>(b1)}, b{std::span<char>(b2)};
  std::printf("%d %d\n", (int)noexcept(swap(a,b)), (int)(a.span().data()!=nullptr)); }'''),
 dict(slug="13-c-FILE", feature="std::FILE", paper="C89", page="io/c/FILE",
      code=r'''#include <cstdio>
int main(){ std::FILE* f = std::tmpfile(); if(!f){ std::printf("nofile\n"); return 0; }
  std::fputs("hi", f); std::rewind(f); char buf[8]{};
  size_t n = std::fread(buf, 1, 2, f); std::printf("%zu %d\n", n, std::ferror(f)); std::fclose(f); }'''),
 dict(slug="14-basic-const-iterator", feature="std::basic_const_iterator", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> it(a);
  std::printf("%d %d\n", *it, (int)std::is_same_v<decltype(*it), const int&>); }'''),
 dict(slug="15-basic-const-iterator-dup2", feature="std::basic_const_iterator (ctor from iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: ++ / [] on basic_const_iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; std::basic_const_iterator<int*> it(a);
  ++it; std::printf("%d %d\n", *it, it[1]); }'''),
 dict(slug="16-basic-const-iterator-dup3", feature="std::basic_const_iterator (comparisons)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: comparison with base iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[3]{1,2,3}; int* p = a; std::basic_const_iterator<int*> it(a+1);
  std::printf("%d %d %d\n", (int)(it == p+1), (int)(p+1 == it), (int)(it != p)); }'''),
 dict(slug="17-basic-const-iterator-dup4", feature="std::basic_const_iterator (make_const_iterator / iterator_concept)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: base() and iterator_concept",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{7,8}; auto ci = std::make_const_iterator(a);
  std::printf("%d %d\n", *ci, (int)(ci.base()==a+0)); }'''),
 dict(slug="18-basic-const-iterator-dup5", feature="std::basic_const_iterator (iter_move)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: ranges::iter_move returns const rvalue",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{7,8}; std::basic_const_iterator<int*> it(a);
  std::printf("%d\n", std::ranges::iter_move(it)); }'''),
 dict(slug="19-basic-const-iterator-dup6", feature="std::basic_const_iterator (operator- / difference)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: operator- difference",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[4]{1,2,3,4}; std::basic_const_iterator<int*> b(a), e(a+4);
  std::printf("%ld %d\n", (long)(e - b), *(b + 2)); }'''),
 dict(slug="20-basic-const-iterator-dup7", feature="std::basic_const_iterator (common_type / const_iterator)", paper="P2278R4 (C++23)", page="iterator/basic const iterator",
      note="duplicate page within batch — aspect: std::const_iterator alias + common_type",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[2]{5,6}; std::const_iterator<int*> ci(a);
  using C = std::common_type_t<std::const_iterator<int*>, std::const_iterator<int*>>;
  std::printf("%d %d\n", *ci, (int)std::is_same_v<C, std::const_iterator<int*>>); }'''),
]
