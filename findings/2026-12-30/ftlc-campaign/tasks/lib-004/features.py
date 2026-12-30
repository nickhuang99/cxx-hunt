STD = "c++26"
FEATURES = [
 dict(slug="01-inplace-vector-swap2", feature="std::swap(std::inplace_vector)", paper="P0843R14", page="container/inplace_vector/swap2",
      code=r'''#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int,4> a{1,2}, b{3,4,5};
  std::swap(a, b);
  printf("%zu %zu %d %d\n", a.size(), b.size(), a[0], b[0]); }'''),
 dict(slug="02-inplace-vector-erase2", feature="std::erase, std::erase_if(std::inplace_vector)", paper="P0843R14", page="container/inplace_vector/erase2",
      code=r'''#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int,8> v{1,2,3,2,4,2};
  auto n1 = std::erase(v, 2);
  auto n2 = std::erase_if(v, [](int x){ return x > 3; });
  printf("%zu %zu %zu %d\n", n1, n2, v.size(), v.back()); }'''),
 dict(slug="03-inplace-vector-operator-cmp", feature="operator==,<=>(std::inplace_vector)", paper="P0843R14", page="container/inplace_vector/operator_cmp",
      code=r'''#include <inplace_vector>
#include <compare>
#include <cstdio>
int main(){ std::inplace_vector<int,4> a{1,2}, b{1,3}, c{1,2};
  printf("%d %d %d\n", (int)(a == c), (int)(a < b), (int)((a <=> b) < 0)); }'''),
 dict(slug="04-span-at", feature="std::span::at (const)", paper="P2821R5", page="container/span/at",
      code=r'''#include <span>
#include <cstdio>
int main(){ int a[3] = {10,20,30};
  const std::span<int> s(a);
  printf("%d %d\n", s.at(0), s.at(2)); }'''),
 dict(slug="05-span-at-mutable", feature="std::span::at (mutable)", paper="P2821R5", page="container/span/at",
      code=r'''#include <span>
#include <cstdio>
int main(){ int a[3] = {1,2,3};
  std::span<int> s(a);
  s.at(1) = 42;
  printf("%d\n", a[1]); }'''),
 dict(slug="06-span-back", feature="std::span::back", paper="P2821R5", page="container/span/back",
      code=r'''#include <span>
#include <cstdio>
int main(){ int a[3] = {4,5,6};
  std::span<int> s(a);
  s.back() = 9;
  printf("%d %d\n", s.back(), s.front()); }'''),
 dict(slug="07-complex-get", feature="std::get(std::complex)", paper="P2819R2", page="numeric/complex/get",
      code=r'''#include <complex>
#include <cstdio>
int main(){ std::complex<double> z(3.0, 4.0);
  printf("%.1f %.1f %.1f\n", std::get<0>(z), std::get<1>(z), std::get<std::complex<double>>(z).real()); }'''),
 dict(slug="08-filebuf-native-handle", feature="std::basic_filebuf::native_handle", paper="P1759R6", page="io/basic_filebuf/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; fb.open("/dev/null", std::ios::out);
  auto h = fb.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="09-filebuf-native-handle-const", feature="std::basic_filebuf::native_handle (const)", paper="P1759R6", page="io/basic_filebuf/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::filebuf fb; fb.open("/dev/null", std::ios::in);
  const std::filebuf &cfb = fb;
  auto h = cfb.native_handle(); (void)h; printf("const-ok\n"); }'''),
 dict(slug="10-ofstream-native-handle", feature="std::basic_ofstream::native_handle", paper="P1759R6", page="io/basic_ofstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  auto h = o.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="11-ofstream-native-handle-const", feature="std::basic_ofstream::native_handle (const)", paper="P1759R6", page="io/basic_ofstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  const std::ofstream &co = o;
  auto h = co.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="12-fstream-native-handle", feature="std::basic_fstream::native_handle", paper="P1759R6", page="io/basic_fstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  auto h = f.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="13-fstream-native-handle-const", feature="std::basic_fstream::native_handle (const)", paper="P1759R6", page="io/basic_fstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  const std::fstream &cf = f;
  auto h = cf.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="14-ifstream-native-handle", feature="std::basic_ifstream::native_handle", paper="P1759R6", page="io/basic_ifstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  auto h = i.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="15-ifstream-native-handle-const", feature="std::basic_ifstream::native_handle (const)", paper="P1759R6", page="io/basic_ifstream/native_handle",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  const std::ifstream &ci = i;
  auto h = ci.native_handle(); (void)h; printf("ok\n"); }'''),
 dict(slug="16-fstream-rdbuf", feature="std::basic_fstream::rdbuf", paper="P1759R6", page="io/basic_fstream/rdbuf",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::fstream f("/dev/null");
  auto *b = f.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }'''),
 dict(slug="17-ofstream-rdbuf", feature="std::basic_ofstream::rdbuf", paper="P1759R6", page="io/basic_ofstream/rdbuf",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ofstream o("/dev/null");
  auto *b = o.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }'''),
 dict(slug="18-ifstream-rdbuf", feature="std::basic_ifstream::rdbuf", paper="P1759R6", page="io/basic_ifstream/rdbuf",
      code=r'''#include <fstream>
#include <cstdio>
int main(){ std::ifstream i("/dev/null");
  auto *b = i.rdbuf();
  printf("%d\n", (int)(b != nullptr)); }'''),
 dict(slug="19-atomic-ref-address", feature="std::atomic_ref::address", paper="P1960R0", page="atomic/atomic_ref/address",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ int x = 0;
  std::atomic_ref<int> r(x);
  printf("%d\n", (int)(r.address() == &x)); }'''),
 dict(slug="20-atomic-ref-fetch-max", feature="std::atomic_ref::fetch_max", paper="P0493R5", page="atomic/atomic_ref/fetch_max",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ int x = 5;
  std::atomic_ref<int> r(x);
  int old = r.fetch_max(9);
  printf("%d %d\n", old, x); }'''),
]
