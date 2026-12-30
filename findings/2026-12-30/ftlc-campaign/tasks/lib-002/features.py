STD = "c++26"
FEATURES = [
 dict(slug="01-ranges-concat-view", feature="std::ranges::concat_view", paper="P2542R8", page="ranges/concat_view",
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2}, b{3};
  std::ranges::concat_view v(a, b, a);
  int n = 0, sum = 0;
  for (int x : v) { ++n; sum += x; }
  printf("n=%d sum=%d\n", n, sum); }'''),
 dict(slug="02-ranges-cache-latest-view", feature="std::ranges::cache_latest_view (views::cache_latest)", paper="P3138R5", page="ranges/cache_latest_view", page_missing=True,
      code=r'''#include <ranges>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> a{1,2,3};
  auto v = std::views::cache_latest(a);
  auto it = v.begin(); int x = *it; ++it; int y = *it;
  printf("%d %d\n", x, y); }''',
      note="本地镜像无 ranges/cache_latest_view.html"),
 dict(slug="03-numeric-linalg", feature="std::linalg (BLAS-LAPACK algorithms)", paper="P1673R13", page="numeric/linalg",
      code=r'''#include <linalg>
#include <vector>
#include <cstdio>
int main(){ std::vector<float> a{1,2,3}, b{4,5,6};
  std::linalg::vector_norm2(std::linalg::in_vec, a);
  printf("ok\n"); }'''),
 dict(slug="04-numeric-simd", feature="std::simd (data-parallel types)", paper="P1928R15", page="numeric/simd",
      code=r'''#include <simd>
#include <cstdio>
int main(){ std::simd::vec<int, 4> a(1); std::simd::vec<int, 4> b = a + a;
  printf("%d\n", (int)b[0]); }''', verdict_override="ftlc-unsupported",
      note="ftlc 无 <simd> 头（'simd' file not found）= known #937 (open)；gcc 16.2/clang23(gcc16头) cc=0 实测"),
 dict(slug="05-add-sat", feature="std::add_sat", paper="P0543R3", page="numeric/add_sat",
      code=r'''#include <numeric>
#include <cstdio>
#include <limits>
int main(){ printf("%d %d %u\n", (int)std::add_sat(200, 100), (int)std::add_sat(-200, -100), std::add_sat(1u, 2u));
  printf("%d\n", (int)std::add_sat<signed char>(100, 100)); }'''),
 dict(slug="06-sub-sat", feature="std::sub_sat", paper="P0543R3", page="numeric/sub_sat",
      code=r'''#include <numeric>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::sub_sat(-120, 100), (int)std::sub_sat(100, 200), (int)std::sub_sat<signed char>(-100, 100)); }'''),
 dict(slug="07-saturate-cast", feature="std::saturate_cast", paper="P0543R3", page="numeric/saturate_cast",
      code=r'''#include <numeric>
#include <cstdio>
int main(){ printf("%d %u %d\n", std::saturate_cast<int>(300.0), std::saturate_cast<unsigned>(-5), std::saturate_cast<signed char>(1000)); }'''),
 dict(slug="08-mul-sat", feature="std::mul_sat", paper="P0543R3", page="numeric/mul_sat",
      code=r'''#include <numeric>
#include <cstdio>
int main(){ printf("%d %d %d\n", (int)std::mul_sat(1000, 1000), (int)std::mul_sat(-1000, 1000), (int)std::mul_sat<signed char>(20, 20)); }'''),
 dict(slug="09-div-sat", feature="std::div_sat", paper="P0543R3", page="numeric/div_sat",
      code=r'''#include <numeric>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::div_sat(-32768, -1), (int)std::div_sat(100, -3)); }'''),
 dict(slug="10-owner-hash", feature="std::owner_hash", paper="P1901R2", page="memory/owner_hash",
      code=r'''#include <memory>
#include <unordered_set>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(5);
  std::unordered_set<std::shared_ptr<int>, std::owner_hash, std::owner_equal> s;
  s.insert(p); s.insert(p);
  printf("n=%zu\n", s.size()); }'''),
 dict(slug="11-owner-equal", feature="std::owner_equal", paper="P1901R2", page="memory/owner_equal",
      code=r'''#include <memory>
#include <cstdio>
int main(){ auto p = std::make_shared<int>(1), q = p, r = std::make_shared<int>(1);
  std::owner_equal eq;
  printf("%d %d\n", (int)eq(p, q), (int)eq(p, r)); }'''),
 dict(slug="12-is-sufficiently-aligned", feature="std::is_sufficiently_aligned", paper="P2897R0", page="memory/is_sufficiently_aligned",
      code=r'''#include <memory>
#include <cstdio>
int main(){ alignas(16) int x = 0;
  printf("%d %d\n", (int)std::is_sufficiently_aligned<8>(&x), (int)std::is_sufficiently_aligned<32>(&x)); }'''),
 dict(slug="13-utility-nontype", feature="std::nontype, std::nontype_t", paper="P2781R4", page="utility/nontype",
      code=r'''#include <utility>
#include <cstdio>
int main(){ constexpr std::nontype_t<3> v;
  printf("%d\n", (int)decltype(v)::value); }'''),
 dict(slug="14-atomic-fetch-max", feature="std::atomic_fetch_max / atomic_fetch_max_explicit", paper="P0493R5", page="atomic/atomic_fetch_max",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_max(&a, 9);
  printf("%d %d\n", r, a.load()); }'''),
 dict(slug="15-atomic-fetch-min", feature="std::atomic_fetch_min / atomic_fetch_min_explicit", paper="P0493R5", page="atomic/atomic_fetch_min",
      code=r'''#include <atomic>
#include <cstdio>
int main(){ std::atomic<int> a{5};
  int r = std::atomic_fetch_min(&a, 2);
  int r2 = std::atomic_fetch_min_explicit(&a, 1, std::memory_order_acq_rel);
  printf("%d %d %d\n", r, r2, a.load()); }'''),
 dict(slug="16-text-encoding", feature="std::text_encoding", paper="P1885R12 P2862R1", page="text/text_encoding",
      code=r'''#include <text_encoding>
#include <cstdio>
int main(){ auto e = std::text_encoding::literal();
  printf("%d %s\n", (int)e.mib(), e.name()); }'''),
 dict(slug="17-ranges-generate-random", feature="std::ranges::generate_random", paper="P1068R11", page="algorithm/ranges/generate_random",
      code=r'''#include <algorithm>
#include <random>
#include <vector>
#include <cstdio>
int main(){ std::mt19937 gen(42); std::vector<int> v(4);
  std::ranges::generate_random(v, gen);
  printf("%d %d\n", v[0], v[3]); }'''),
 dict(slug="18-header-debugging", feature="<debugging> header", paper="P2546R5", page="header/debugging",
      code=r'''#include <debugging>
#include <cstdio>
int main(){ std::is_debugger_present(); printf("ok\n"); }'''),
 dict(slug="19-header-inplace-vector", feature="<inplace_vector> header", paper="P0843R14", page="header/inplace_vector",
      code=r'''#include <inplace_vector>
#include <cstdio>
int main(){ std::inplace_vector<int, 3> v{1,2};
  v.push_back(3);
  printf("%zu %d %d\n", v.size(), v.back(), (int)v.at(0)); }'''),
 dict(slug="20-header-text-encoding", feature="<text_encoding> header", paper="P1885R12", page="header/text_encoding",
      code=r'''#include <text_encoding>
#include <cstdio>
int main(){ printf("%d\n", (int)std::text_encoding::literal().mib()); }'''),
]
