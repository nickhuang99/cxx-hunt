STD = "c++26"
FEATURES = [
 dict(slug="01-numeric-header", feature="<numeric> header (C++26 additions)", paper="P0543R3", page="numeric",
      code=r'''#include <numeric>
#include <cstdio>
int main(){ int a[3] = {1,2,3}; printf("%d\n", std::accumulate(a, a+3, 0)); }'''),
 dict(slug="02-complex-tuple-size", feature="std::tuple_size<std::complex>", paper="P2819R2", page="numeric/complex/tuple_size",
      code=r'''#include <complex>
#include <cstdio>
int main(){ printf("%zu\n", (size_t)std::tuple_size_v<std::complex<double>>); }'''),
 dict(slug="03-complex-tuple-element", feature="std::tuple_element<std::complex>", paper="P2819R2", page="numeric/complex/tuple_element",
      code=r'''#include <complex>
#include <cstdio>
int main(){ printf("%d %d\n", (int)std::is_same_v<std::tuple_element_t<0, std::complex<double>>, double>,
   (int)std::is_same_v<std::tuple_element_t<1, std::complex<float>>, float>); }'''),
 dict(slug="04-complex-tuple-size-const", feature="std::tuple_size<std::complex> (const form)", paper="P2819R2", page="numeric/complex/tuple_size",
      code=r'''#include <complex>
#include <cstdio>
int main(){ const std::complex<float> z(1,2);
  printf("%zu\n", (size_t)std::tuple_size<decltype(z)>::value); }'''),
 dict(slug="05-complex-tuple-element-const", feature="std::tuple_element<std::complex> (const form)", paper="P2819R2", page="numeric/complex/tuple_element",
      code=r'''#include <complex>
#include <cstdio>
int main(){ using T = std::tuple_element<1, std::complex<long double>>::type;
  printf("%d\n", (int)std::is_same_v<T, long double>); }'''),
 dict(slug="06-numeric-constants", feature="std::numeric_constants / <numbers> (C++26)", paper="P2592R3", page="numeric/constants",
      code=r'''#include <numbers>
#include <cstdio>
int main(){ printf("%.15f\n", std::numbers::pi); }'''),
 dict(slug="07-philox-operator-cmp", feature="std::philox_engine operator==/<=>", paper="P2075R6", page="numeric/random/philox_engine/operator_cmp",
      code=r'''#include <random>
#include <cstdio>
int main(){ std::philox4x32 a(7), b(7), c(8);
  printf("%d %d\n", (int)(a == b), (int)(a == c)); }'''),
 dict(slug="08-philox-operator-ltltgtgt", feature="std::philox_engine operator<< / >>", paper="P2075R6", page="numeric/random/philox_engine/operator_ltltgtgt",
      code=r'''#include <random>
#include <sstream>
#include <cstdio>
int main(){ std::philox4x32 a(42); std::ostringstream os; os << a;
  std::philox4x32 b(1); std::istringstream is(os.str()); is >> b;
  printf("%d\n", (int)(a == b)); }'''),
 dict(slug="09-philox-max", feature="std::philox_engine::max", paper="P2075R6", page="numeric/random/philox_engine/max",
      code=r'''#include <random>
#include <cstdio>
int main(){ printf("%u\n", (unsigned)std::philox4x32::max()); }'''),
 dict(slug="10-complex-operator-ltltgtgt", feature="operator<< / >> for std::complex", paper="N/A (C++98)", page="numeric/complex/operator_ltltgtgt",
      code=r'''#include <complex>
#include <sstream>
#include <cstdio>
int main(){ std::ostringstream os; os << std::complex<double>(1.5, -2.5);
  std::complex<double> z; std::istringstream is(os.str()); is >> z;
  printf("%.1f %.1f\n", z.real(), z.imag()); }'''),
 dict(slug="11-numeric-complex-page", feature="std::complex (C++26 range/get support)", paper="P2819R2", page="numeric/complex",
      code=r'''#include <complex>
#include <cstdio>
int main(){ std::complex<double> z(1, 2); printf("%.1f\n", std::real(z)); }'''),
 dict(slug="12-variant-visit", feature="std::visit (C++26 overload)", paper="P2637R3", page="utility/variant/visit",
      code=r'''#include <variant>
#include <cstdio>
struct V { int operator()(int x) const { return x; } int operator()(double x) const { return (int)x; } };
int main(){ std::variant<int, double> v(2.5);
  printf("%d\n", std::visit(V{}, v)); }'''),
 dict(slug="13-variant-visit-rvalue", feature="std::visit (rvalue overload, C++26)", paper="P2637R3", page="utility/variant/visit",
      code=r'''#include <variant>
#include <cstdio>
struct V { int operator()(int& x) const { return 1; } int operator()(int&& x) const { return 2; } };
int main(){ std::variant<int> v(5);
  printf("%d %d\n", std::visit(V{}, v), std::visit(V{}, std::move(v))); }'''),
 dict(slug="14-error-header", feature="<error> header", paper="P2546R5", page="error",
      code=r'''#include <error>
#include <cstdio>
int main(){ printf("ok\n"); }'''),
 dict(slug="15-optional-begin", feature="std::optional::begin", paper="P3168R2", page="utility/optional/begin",
      code=r'''#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(5); printf("%d\n", *o.begin()); }'''),
 dict(slug="16-optional-end", feature="std::optional::end", paper="P3168R2", page="utility/optional/end",
      code=r'''#include <optional>
#include <cstdio>
int main(){ std::optional<int> o(5); printf("%d\n", (int)(o.end() - o.begin())); }'''),
 dict(slug="17-optional-begin-range", feature="std::optional as range (begin)", paper="P3168R2", page="utility/optional/begin",
      code=r'''#include <optional>
#include <cstdio>
int main(){ std::optional<int> a(3), b;
  int n = 0; for (int x : a) n += x; for (int x : b) n += x;
  printf("%d\n", n); }'''),
 dict(slug="18-optional-end-empty", feature="std::optional::end (engaged/empty)", paper="P3168R2", page="utility/optional/end",
      code=r'''#include <optional>
#include <cstdio>
int main(){ std::optional<int> b; printf("%d\n", (int)(b.begin() == b.end())); }'''),
 dict(slug="19-reference-wrapper-operator-cmp", feature="std::reference_wrapper::operator()", paper="P2944R3", page="utility/functional/reference_wrapper/operator_cmp",
      code=r'''#include <functional>
#include <cstdio>
struct F { int v; int operator()(int x) const { return x + v; } };
int main(){ F f{10}; auto r = std::ref(f);
  printf("%d\n", r(5)); }'''),
 dict(slug="20-copyable-function-swap2", feature="std::swap(std::copyable_function)", paper="P2548R6", page="utility/functional/copyable_function/swap2",
      code=r'''#include <functional>
#include <cstdio>
int main(){ std::copyable_function<int()> a = []{ return 1; }, b = []{ return 2; };
  std::swap(a, b);
  printf("%d %d\n", a(), b()); }'''),
]
