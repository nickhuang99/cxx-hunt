STD = "c++20"
FEATURES = [
 dict(slug="01-tuple-operator-cmp", feature="std::tuple operator== / <=>", paper="P1614R2", page="utility/tuple/operator_cmp",
      code=r'''#include <tuple>
#include <cstdio>
int main(){ std::tuple<int,char> a{1,'x'}, b{1,'y'}, c{1,'x'};
  printf("%d %d %d %d\n", (int)(a==c), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }'''),
 dict(slug="02-type-index-operator-cmp", feature="std::type_index operator== / <", paper="N/A", page="types/type_index/operator_cmp",
      code=r'''#include <typeindex>
#include <typeinfo>
#include <cstdio>
int main(){ std::type_index a(typeid(int)), b(typeid(int)), c(typeid(double));
  printf("%d %d %d %d\n", (int)(a==b), (int)(a!=c), (int)(a!=b), (int)(a==c)); }'''),
 dict(slug="03-sub-match-operator-cmp", feature="std::sub_match operator== / compare", paper="N/A", page="regex/sub_match/operator_cmp",
      code=r'''#include <regex>
#include <cstdio>
int main(){ std::cmatch m; std::regex_search("xabcy", m, std::regex("(abc)"));
  printf("%d %d %zu\n", (int)(m[1] == m[1]), (int)m[1].compare("abc"), (size_t)m[1].length()); }'''),
 dict(slug="04-decay-copy", feature="std::decay_t / decay-copy (exposition-only)", paper="P0896R4", page="standard_library/decay_copy",
      code=r'''#include <type_traits>
#include <cstdio>
#include <utility>
#include <ranges>
int main(){
  int arr[3] = {1,2,3};
  std::decay_t<decltype(arr)> c{};
  int x = 5;
  std::ranges::single_view<int> v(x);
  printf("%d %d %d\n", (int)std::is_same_v<std::decay_t<int&>, int>, (int)(c[0] == 0), (int)*v.begin()); }'''),
 dict(slug="05-header-bitset", feature="<bitset> header", paper="N/A", page="header/bitset",
      code=r'''#include <bitset>
#include <cstdio>
int main(){ std::bitset<8> b(0b1010); b.set(0);
  printf("%zu %d %s\n", b.count(), (int)b.test(1), b.to_string().c_str()); }'''),
 dict(slug="06-endian", feature="std::endian", paper="P0466R5", page="types/endian",
      code=r'''#include <bit>
#include <cstdio>
int main(){
  printf("%d\n", (int)(std::endian::native == std::endian::little));
  printf("%d\n", (int)(std::endian::native == std::endian::big)); }'''),
 dict(slug="07-has-single-bit", feature="std::has_single_bit", paper="P0556R3", page="numeric/has_single_bit",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d %d\n", (int)std::has_single_bit(8u), (int)std::has_single_bit(6u), (int)std::has_single_bit(0u), (int)std::has_single_bit(1u)); }'''),
 dict(slug="08-bit-ceil", feature="std::bit_ceil", paper="P0556R3", page="numeric/bit_ceil",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%u %u %u\n", std::bit_ceil(5u), std::bit_ceil(8u), std::bit_ceil(1u)); }'''),
 dict(slug="09-bit-floor", feature="std::bit_floor", paper="P0556R3", page="numeric/bit_floor",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%u %u %u\n", std::bit_floor(5u), std::bit_floor(8u), std::bit_floor(0u)); }'''),
 dict(slug="10-bit-width", feature="std::bit_width", paper="P0556R3", page="numeric/bit_width",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%u %u %u\n", std::bit_width(5u), std::bit_width(8u), std::bit_width(0u)); }'''),
 dict(slug="11-rotl", feature="std::rotl", paper="P0556R3", page="numeric/rotl",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%u %u\n", std::rotl(0x80000001u, 1), std::rotl<unsigned char>(0x81, 1)); }'''),
 dict(slug="12-rotr", feature="std::rotr", paper="P0556R3", page="numeric/rotr",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%u %u\n", std::rotr(0x00000003u, 1), std::rotr<unsigned char>(0x03, 1)); }'''),
 dict(slug="13-countl-zero", feature="std::countl_zero", paper="P0556R3", page="numeric/countl_zero",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countl_zero(1u), std::countl_zero(0u), std::countl_zero<unsigned char>(0x80)); }'''),
 dict(slug="14-countl-one", feature="std::countl_one", paper="P0556R3", page="numeric/countl_one",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countl_one(0x80000000u), std::countl_one(0u), std::countl_one<unsigned char>(0x0f)); }'''),
 dict(slug="15-countr-zero", feature="std::countr_zero", paper="P0556R3", page="numeric/countr_zero",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countr_zero(8u), std::countr_zero(0u), std::countr_zero<unsigned char>(0x10)); }'''),
 dict(slug="16-countr-one", feature="std::countr_one", paper="P0556R3", page="numeric/countr_one",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::countr_one(7u), std::countr_one(0u), std::countr_one<unsigned char>(0xf0)); }'''),
 dict(slug="17-popcount", feature="std::popcount", paper="P0556R3", page="numeric/popcount",
      code=r'''#include <bit>
#include <cstdio>
int main(){ printf("%d %d %d\n", std::popcount(0b1011u), std::popcount(0u), std::popcount<unsigned char>(0xff)); }'''),
 dict(slug="18-coroutine-handle-hash", feature="std::hash<std::coroutine_handle<>>", paper="P0664R8", page="coroutine/coroutine_handle/hash",
      code=r'''#include <coroutine>
#include <cstdio>
#include <functional>
int main(){
  std::coroutine_handle<> h;
  std::hash<std::coroutine_handle<>> hh; size_t v = hh(h);
  printf("%d %d\n", (int)(v == hh(std::coroutine_handle<>{})), (int)(h == nullptr)); }'''),
 dict(slug="19-coroutine-handle-operator-cmp", feature="std::coroutine_handle operator==", paper="P0664R8", page="coroutine/coroutine_handle/operator_cmp",
      code=r'''#include <coroutine>
#include <cstdio>
int main(){ std::coroutine_handle<> a, b;
  printf("%d %d %d\n", (int)(a==b), (int)(a!=b), (int)(a==nullptr)); }'''),
 dict(slug="20-header-atomic", feature="<atomic> header", paper="N/A", page="header/atomic",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{0};
  int r = a.fetch_add(2); a.store(5);
  printf("%d %d\n", r, a.load()); }'''),
]
