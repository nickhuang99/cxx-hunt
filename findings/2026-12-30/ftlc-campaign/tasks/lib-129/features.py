STD = "c++20"
FEATURES = [
 dict(slug="01-io-basic-stringstream-str", feature="std::basic_stringstream::str", paper="N4861", page="io/basic stringstream/str",
      code=r'''#include <sstream>
#include <string>
#include <cstdio>
int main(){ std::stringstream ss; ss << "abc" << 7;
  std::string s = ss.str();
  std::stringstream t; t.str("xy");
  std::printf("%s %s %zu\n", s.c_str(), t.str().c_str(), t.str().size()); }'''),
 dict(slug="02-io-basic-stringstream-view", feature="std::basic_stringstream::view", paper="P1206R7 (C++20)", page="io/basic stringstream/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "hello" << 42; ss.seekg(0);
  std::string_view sv = ss.view();
  std::printf("size=%zu first=%c\n", sv.size(), sv[0]); }'''),
 dict(slug="03-io-basic-stringstream-view-dup", feature="std::basic_stringstream::view (const, growth)", paper="P1206R7 (C++20)", page="io/basic stringstream/view",
      note="duplicate page within batch (same as 02) — aspect: const view + growth",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "abcd"; const auto& cs = ss;
  std::string_view a = cs.view();
  ss << "efghijklmnop"; std::string_view b = ss.view();
  std::printf("a=%zu b=%zu\n", a.size(), b.size()); }'''),
 dict(slug="04-io-basic-syncbuf-get-allocator", feature="std::basic_syncbuf::get_allocator", paper="P0053R7 (C++20)", page="io/basic syncbuf/get allocator",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; auto a = sb.get_allocator();
  std::basic_syncbuf<char> s2{nullptr, std::allocator<char>{}};
  std::printf("same=%d wrapped=%d\n", (int)(a == s2.get_allocator()), s2.get_wrapped() == nullptr); }'''),
 dict(slug="05-io-basic-syncbuf-set-emit-on-sync", feature="std::basic_syncbuf::set_emit_on_sync", paper="P0053R7 (C++20)", page="io/basic syncbuf/set emit on sync",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; sb.set_emit_on_sync(true);
  std::printf("emitted_start=%d\n", (int)sb.emit());
  std::basic_syncbuf<char> s2; s2.set_emit_on_sync(false); std::printf("emit2=%d\n", (int)s2.emit()); }'''),
 dict(slug="06-io-basic-syncbuf-swap2", feature="std::swap(std::basic_syncbuf)", paper="P0053R7 (C++20)", page="io/basic syncbuf/swap2",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b;
  a.swap(b); std::swap(a, b);
  std::printf("swapped ok\n"); }'''),
 dict(slug="07-io-basic-syncbuf-swap2-dup", feature="std::swap(std::basic_syncbuf) (member swap / emit flag)", paper="P0053R7 (C++20)", page="io/basic syncbuf/swap2",
      note="duplicate page within batch (same as 06) — aspect: ADL swap + emit flag state",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b; a.set_emit_on_sync(true);
  swap(a, b); std::printf("a=%d\n", (int)a.emit());
  a.swap(b); std::printf("done\n"); }'''),
 dict(slug="08-io-basic-syncbuf-sync", feature="std::basic_syncbuf::sync", paper="P0053R7 (C++20)", page="io/basic syncbuf/sync",
      code=r'''#include <syncstream>
#include <sstream>
#include <cstdio>
struct SB : std::basic_syncbuf<char> { using basic_syncbuf<char>::basic_syncbuf; int do_sync(){ return sync(); } };
int main(){ SB sb{static_cast<std::streambuf*>(nullptr)}; std::printf("rc=%d\n", sb.do_sync()); }'''),
 dict(slug="09-io-manip-endl", feature="std::endl", paper="N4861", page="io/manip/endl",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << "ab" << std::endl << "cd";
  std::string s = os.str();
  std::printf("len=%zu nl=%d%s\n", s.size(), (int)(s[2]=='\n'), ""); }'''),
 dict(slug="10-io-manip-unitbuf", feature="std::unitbuf / std::nounitbuf", paper="N4861", page="io/manip/unitbuf",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::unitbuf << "x" << std::nounitbuf << "y";
  std::printf("s=%s\n", os.str().c_str()); }'''),
 dict(slug="11-iterator-back-inserter", feature="std::back_inserter", paper="N4861", page="iterator/back inserter",
      code=r'''#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto bi = std::back_inserter(v);
  *bi = 3; ++bi; *bi = 4; std::list<int> l; auto bl = std::back_inserter(l);
  bl = 9; std::printf("v=%zu last=%d l=%zu\n", v.size(), v.back(), l.size()); }'''),
 dict(slug="12-iterator-common-iterator-common-iterator", feature="std::common_iterator::common_iterator (constructor)", paper="P0896R4 (C++20)", page="iterator/common iterator/common iterator",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a,3}}; CI i2{std::default_sentinel}; CI i3{i1};
  std::printf("v=%d eqsent=%d cp=%d\n", *i1, i2==CI{std::counted_iterator{a,0}}, *i3); }'''),
 dict(slug="13-iterator-common-iterator-incrementable-traits", feature="std::incrementable_traits<std::common_iterator>", paper="P0896R4 (C++20)", page="iterator/common iterator/incrementable traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<long*>, std::default_sentinel_t>;
  std::printf("diff=%d long=%d\n", (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::incrementable_traits<CI>::difference_type, long>); }'''),
 dict(slug="14-iterator-common-iterator-incrementable-traits-dup", feature="std::incrementable_traits<std::common_iterator> (difference_type)", paper="P0896R4 (C++20)", page="iterator/common iterator/incrementable traits",
      note="duplicate page within batch (same as 13) — aspect: difference_type == ptrdiff_t",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  using IT = std::incrementable_traits<CI>;
  std::printf("diff=%d long=%d\n", (int)std::is_same_v<IT::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<IT::difference_type, long>); }'''),
 dict(slug="15-iterator-common-iterator-iter-move", feature="std::ranges::iter_move(std::common_iterator)", paper="P0896R4 (C++20)", page="iterator/common iterator/iter move",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"ab","cd"};
  using CI = std::common_iterator<std::counted_iterator<std::vector<std::string>::iterator>, std::default_sentinel_t>;
  CI it{std::counted_iterator{v.begin(), 2}};
  std::string s = std::ranges::iter_move(it);
  std::printf("moved=[%s]\n", s.c_str()); }'''),
 dict(slug="16-iterator-common-iterator-iter-swap", feature="std::ranges::iter_swap(std::common_iterator)", paper="P0896R4 (C++20)", page="iterator/common iterator/iter swap",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI x{std::counted_iterator<int*>{a, 3}}, y{std::counted_iterator<int*>{a+2, 1}};
  std::ranges::iter_swap(x, y);
  std::printf("a=%d,%d,%d\n", a[0], a[1], a[2]); }'''),
 dict(slug="17-iterator-common-iterator-iterator-traits", feature="std::iterator_traits<std::common_iterator>", paper="P0896R4 (C++20)", page="iterator/common iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("value=%d diff=%d cat=%d\n",
    (int)std::is_same_v<std::iterator_traits<CI>::value_type, int>,
    (int)std::is_same_v<std::iterator_traits<CI>::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<std::iterator_traits<CI>::iterator_category, std::forward_iterator_tag>); }'''),
 dict(slug="18-iterator-common-iterator-iterator-traits-dup", feature="std::iterator_traits<std::common_iterator> (pointer/reference)", paper="P0896R4 (C++20)", page="iterator/common iterator/iterator traits",
      note="duplicate page within batch (same as 17) — aspect: pointer/reference",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("ref=%d ptr=%d\n", (int)std::is_same_v<std::iterator_traits<CI>::reference, int&>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }'''),
 dict(slug="19-iterator-common-iterator-operator-arith", feature="std::common_iterator operator++", paper="P0896R4 (C++20)", page="iterator/common iterator/operator arith",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 4}}; ++it; auto p = it++; ++it;
  std::printf("v=%d old=%d\n", *it, *p); }'''),
 dict(slug="20-iterator-common-iterator-operator-cmp", feature="std::common_iterator operator==", paper="P0896R4 (C++20)", page="iterator/common iterator/operator cmp",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{0,1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI i1{std::counted_iterator{a + 0, 2}}, i2{std::counted_iterator{a + 1, 2}}, i3{std::counted_iterator{a + 0, 3}};
  CI e{std::default_sentinel};
  std::printf("ne=%d eq=%d eqe=%d\n", i1!=i2, i1==i3, e==CI{std::counted_iterator{a+0,0}}); }'''),
]
