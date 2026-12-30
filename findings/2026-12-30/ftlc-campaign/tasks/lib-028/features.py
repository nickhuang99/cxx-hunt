STD = "c++20"
FEATURES = [
 dict(slug="01-iterator-common-iterator-operator-star", feature="std::common_iterator::operator*", paper="P0896R4", page="iterator/common iterator/operator*",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 1}}; *it = 7; std::iter_reference_t<CI> r = *it;
  std::printf("r=%d a0=%d\n", r, a[0]); }'''),
 dict(slug="02-iterator-common-iterator-operator-arith", feature="std::common_iterator operator++", paper="P0896R4", page="iterator/common iterator/operator arith",
      code=r'''#include <iterator>
#include <cstdio>
int main(){ int a[]{1,2,3,4};
  using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  CI it{std::counted_iterator<int*>{a, 4}}; ++it; auto p = it++; ++it;
  std::printf("v=%d old=%d\n", *it, *p); }'''),
 dict(slug="03-iterator-common-iterator-incrementable-traits", feature="std::incrementable_traits<std::common_iterator> (difference_type)", paper="P0896R4", page="iterator/common iterator/incrementable traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  using IT = std::incrementable_traits<CI>;
  std::printf("diff=%d long=%d\n", (int)std::is_same_v<IT::difference_type, std::ptrdiff_t>,
    (int)std::is_same_v<IT::difference_type, long>); }'''),
 dict(slug="04-iterator-common-iterator-iterator-traits", feature="std::iterator_traits<std::common_iterator> (pointer/reference)", paper="P0896R4", page="iterator/common iterator/iterator traits",
      code=r'''#include <iterator>
#include <type_traits>
#include <cstdio>
int main(){ using CI = std::common_iterator<std::counted_iterator<int*>, std::default_sentinel_t>;
  std::printf("ref=%d ptr=%d\n", (int)std::is_same_v<std::iterator_traits<CI>::reference, int&>,
    (int)std::is_same_v<std::iterator_traits<CI>::pointer, int*>); }'''),
 dict(slug="05-iterator-make-move-iterator", feature="std::make_move_iterator", paper="N4861", page="iterator/make move iterator",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"abc","de"}; std::vector<std::string> out;
  auto mi = std::make_move_iterator(v.begin()); mi += 1;
  out.emplace_back(*mi);
  std::printf("out=[%s] src=[%s] empty=%d\n", out[0].c_str(), v[1].c_str(), (int)v[1].empty()); }'''),
 dict(slug="06-iterator-back-inserter", feature="std::back_inserter", paper="N4861", page="iterator/back inserter",
      code=r'''#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; auto bi = std::back_inserter(v);
  *bi = 3; ++bi; *bi = 4; std::list<int> l; auto bl = std::back_inserter(l);
  bl = 9; std::printf("v=%zu last=%d l=%zu\n", v.size(), v.back(), l.size()); }'''),
 dict(slug="07-iterator-reverse-iterator-operator-minus", feature="std::reverse_iterator operator-", paper="N4861", page="iterator/reverse iterator/operator-",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4}; auto r = v.rbegin();
  auto r2 = r + 3;
  std::printf("diff=%ld bdiff=%ld val=%d\n", (long)(r2 - r), (long)(r - r2), *r2); }'''),
 dict(slug="08-iterator-move-iterator-operator-arith", feature="std::move_iterator operator++/--/+=", paper="N4861", page="iterator/move iterator/operator arith",
      code=r'''#include <iterator>
#include <string>
#include <vector>
#include <cstdio>
int main(){ std::vector<std::string> v{"aa","bb","cc","dd"};
  auto mi = std::make_move_iterator(v.begin()); mi++; auto old = mi++; mi--; mi += 1;
  std::printf("val=[%s] old=[%s]\n", std::string(*mi).c_str(), std::string(*old).c_str()); }'''),
 dict(slug="09-iterator-move-iterator-operator-minus", feature="std::move_iterator operator-", paper="N4861", page="iterator/move iterator/operator-",
      code=r'''#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2,3,4,5}; auto a = std::make_move_iterator(v.begin()); auto b = a + 3;
  std::printf("d=%ld n=%ld\n", (long)(b - a), (long)(a - b)); }'''),
 dict(slug="10-iterator-next", feature="std::next", paper="N4861", page="iterator/next",
      code=r'''#include <iterator>
#include <list>
#include <vector>
#include <cstdio>
int main(){ std::list<int> l{1,2,3,4}; auto it = l.begin();
  auto j = std::next(it, 2); auto k = std::next(it);
  std::printf("v=%d k=%d\n", *j, *k); std::vector<int> v{1,2,3}; std::printf("vn=%d\n", *std::next(v.begin(), 2)); }'''),
 dict(slug="11-io-basic-syncbuf-get-allocator", feature="std::basic_syncbuf::get_allocator", paper="P0053R7", page="io/basic syncbuf/get allocator",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; auto a = sb.get_allocator();
  std::basic_syncbuf<char> s2{nullptr, std::allocator<char>{}};
  std::printf("same=%d wrapped=%d\n", (int)(a == s2.get_allocator()), s2.get_wrapped() == nullptr); }'''),
 dict(slug="12-io-basic-syncbuf-set-emit-on-sync", feature="std::basic_syncbuf::set_emit_on_sync", paper="P0053R7", page="io/basic syncbuf/set emit on sync",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> sb; sb.set_emit_on_sync(true);
  std::printf("emitted_start=%d\n", (int)sb.emit());
  std::basic_syncbuf<char> s2; s2.set_emit_on_sync(false); std::printf("emit2=%d\n", (int)s2.emit()); }'''),
 dict(slug="13-io-basic-syncbuf-sync", feature="std::basic_syncbuf::sync", paper="P0053R7", page="io/basic syncbuf/sync",
      code=r'''#include <syncstream>
#include <sstream>
#include <cstdio>
struct SB : std::basic_syncbuf<char> { using basic_syncbuf<char>::basic_syncbuf; int do_sync(){ return sync(); } };
int main(){ SB sb{static_cast<std::streambuf*>(nullptr)}; std::printf("rc=%d\n", sb.do_sync()); }'''),
 dict(slug="14-io-basic-syncbuf-swap2", feature="std::swap(std::basic_syncbuf) (via swap2 page)", paper="P0053R7", page="io/basic syncbuf/swap2",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b;
  a.swap(b); std::swap(a, b);
  std::printf("swapped ok\n"); }'''),
 dict(slug="15-io-basic-syncbuf-swap2-2", feature="std::swap(std::basic_syncbuf) (member swap / emit flag)", paper="P0053R7", page="io/basic syncbuf/swap2",
      code=r'''#include <syncstream>
#include <cstdio>
int main(){ std::basic_syncbuf<char> a, b; a.set_emit_on_sync(true);
  swap(a, b); std::printf("a=%d\n", (int)a.emit());
  a.swap(b); std::printf("done\n"); }'''),
 dict(slug="16-io-basic-stringstream-view", feature="std::basic_stringstream::view", paper="P1206R7", page="io/basic stringstream/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "hello" << 42; ss.seekg(0);
  std::string_view sv = ss.view();
  std::printf("size=%zu first=%c\n", sv.size(), sv[0]); }'''),
 dict(slug="17-io-basic-stringstream-view-2", feature="std::basic_stringstream::view (const, growth)", paper="P1206R7", page="io/basic stringstream/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::stringstream ss; ss << "abcd"; const auto& cs = ss;
  std::string_view a = cs.view();
  ss << "efghijklmnop"; std::string_view b = ss.view();
  std::printf("a=%zu b=%zu\n", a.size(), b.size()); }'''),
 dict(slug="18-io-basic-istringstream-view", feature="std::basic_istringstream::view", paper="P1206R7", page="io/basic istringstream/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::istringstream is{"one two three"};
  std::string w; is >> w;
  std::string_view sv = is.view();
  std::printf("w=%s view=[%.*s]\n", w.c_str(), (int)sv.size(), sv.data()); }'''),
 dict(slug="19-io-basic-istringstream-view-2", feature="std::basic_istringstream::view (empty / data)", paper="P1206R7", page="io/basic istringstream/view",
      code=r'''#include <sstream>
#include <string_view>
#include <cstdio>
int main(){ std::istringstream e; std::string_view sv = e.view();
  std::istringstream is{"xyz"}; auto p = is.view().data();
  std::printf("esize=%zu has=%d\n", sv.size(), (int)(p != nullptr)); }'''),
 dict(slug="20-io-basic-stringbuf-get-allocator", feature="std::basic_stringbuf::get_allocator", paper="N4861", page="io/basic stringbuf/get allocator",
      code=r'''#include <sstream>
#include <cstdio>
int main(){ std::basic_stringbuf<char> sb{"abc"}; auto a = sb.get_allocator();
  std::string s = sb.str();
  std::printf("s=%s same=%d len=%zu\n", s.c_str(), (int)(a == std::allocator<char>{}), sb.str().size()); }'''),
]
