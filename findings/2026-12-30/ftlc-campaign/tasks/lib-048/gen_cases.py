STD = 'C++14'
P = '/mnt/sda3/diabloforum/cpp-20250209/en/cpp/'
CASES = [
("shared-lock-swap2", "swap(shared_lock)", "C++14", "非成员 swap(std::shared_lock)（C++14，用 shared_timed_mutex）",
"""// std::swap(std::shared_lock) (C++14) — %(P)sthread/shared_lock/swap2.html
#include <shared_mutex>
#include <cstdio>
int main(){ std::shared_timed_mutex m; std::shared_lock<std::shared_timed_mutex> a(m), b;
  swap(a, b); printf("%d %d\\n", (int)a.owns_lock(), (int)b.owns_lock()); return 0; }"""),
("to-wstring", "to_wstring", "C++14", "std::to_wstring",
"""// std::to_wstring (C++14) — %(P)sstring/basic_string/to_wstring.html
#include <string>
#include <cstdio>
int main(){ std::wstring w = std::to_wstring(42); printf("%d %d\\n", (int)w.size(), (int)(w[0] == L'4')); return 0; }"""),
("string-view-ctor", "string_view::string_view", "C++14", "string_view 构造（C++17 特性，-std=c++14 下三方实测）",
"""// std::basic_string_view::basic_string_view (C++14) — %(P)sstring/basic_string_view/basic_string_view.html
#include <string_view>
#include <cstdio>
int main(){ std::string_view sv("abc"); printf("%zu\\n", sv.size()); return 0; }"""),
("complex", "complex library", "C++14", "complex 库页：加减/abs/real",
"""// std::complex (C++14) — %(P)snumeric/complex.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> a(1,2), b(3,-1); auto c = a + b;
  printf("%.1f %.1f %.2f\\n", c.real(), c.imag(), std::abs(a)); return 0; }"""),
("complex-atanh", "atanh(complex)", "C++14", "std::atanh(complex)",
"""// std::atanh(std::complex) (C++14) — %(P)snumeric/complex/atanh.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::atanh(std::complex<double>(0.5, 0.0)); printf("%.4f %.4f\\n", z.real(), z.imag()); return 0; }"""),
("iterator-data", "std::data", "C++14", "std::data 容器/数组（C++17 特性，-std=c++14 下三方实测）",
"""// std::data (C++14) — %(P)siterator/data.html
#include <iterator>
#include <vector>
#include <cstdio>
int main(){ std::vector<int> v{1,2}; printf("%d\\n", *std::data(v)); return 0; }"""),
("header-semaphore", "header <semaphore>", "C++14", "<semaphore>（C++20 头）在 -std=c++14 下的可用性",
"""// header <semaphore> (C++14) — %(P)sheader/semaphore.html
#include <semaphore>
#include <cstdio>
int main(){ printf("%d\\n", (int)sizeof(int)); return 0; }"""),
("complex-polar", "polar(complex)", "C++14", "std::polar(complex)",
"""// std::polar(std::complex) (C++14) — %(P)snumeric/complex/polar.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::polar(2.0, 0.0); printf("%.2f %.2f\\n", z.real(), z.imag()); return 0; }"""),
("complex-proj", "proj(complex)", "C++14", "std::proj(complex)",
"""// std::proj(std::complex) (C++14) — %(P)snumeric/complex/proj.html
#include <complex>
#include <cstdio>
int main(){ auto z = std::proj(std::complex<double>(3, 4)); printf("%.1f %.1f\\n", z.real(), z.imag()); return 0; }"""),
("complex-ctor", "complex<T>::complex", "C++14", "complex 构造函数形式",
"""// std::complex<T>::complex (C++14) — %(P)snumeric/complex/complex.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> a; std::complex<double> b(2.0); std::complex<double> c(1.0, 3.0);
  printf("%.1f %.1f %.1f\\n", a.real(), b.real(), c.imag()); return 0; }"""),
("complex-assign", "complex<T>::operator=", "C++14", "complex 赋值",
"""// std::complex<T>::operator= (C++14) — %(P)snumeric/complex/operator=.html
#include <complex>
#include <cstdio>
int main(){ std::complex<double> c(1, 2); c = 5.0; double r = c.real(); c = std::complex<double>(2, 3);
  printf("%.1f %.1f\\n", r, c.imag()); return 0; }"""),
("logical-or-void", "logical_or<void>", "C++14", "std::logical_or<void> 透明函数对象",
"""// std::logical_or<void> (C++14) — %(P)sutility/functional/logical_or_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_or<> f; printf("%d %d\\n", (int)f(0, 5), (int)f(1, 0)); return 0; }"""),
("logical-not-void", "logical_not<void>", "C++14", "std::logical_not<void>",
"""// std::logical_not<void> (C++14) — %(P)sutility/functional/logical_not_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_not<> f; printf("%d %d\\n", (int)f(0), (int)f(7)); return 0; }"""),
("ratio", "std::ratio", "C++14", "ratio 运算与 ratio_add",
"""// Compile-time rational arithmetic (C++14) — %(P)snumeric/ratio.html
#include <ratio>
#include <cstdio>
int main(){ using R = std::ratio_add<std::ratio<1,3>, std::ratio<1,6>>::type;
  printf("%ld %ld\\n", (long)R::num, (long)R::den); return 0; }"""),
("ranges-swap", "ranges::swap", "C++14", "std::ranges::swap（C++20 特性，-std=c++14 下三方实测）",
"""// std::ranges::swap (C++14) — %(P)sutility/ranges/swap.html
#include <ranges>
#include <cstdio>
int main(){ int a=1,b=2; std::ranges::swap(a,b); return a==2?0:1; }"""),
("logical-or-void-2", "logical_or<void> (2)", "C++14", "std::logical_or<void> 与指针/成员",
"""// std::logical_or<void> (C++14) — %(P)sutility/functional/logical_or_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_or<void> f; int* p = nullptr; printf("%d %d\\n", (int)f(p, p), (int)f(0, 1)); return 0; }"""),
("logical-not-void-2", "logical_not<void> (2)", "C++14", "std::logical_not<void> 与指针",
"""// std::logical_not<void> (C++14) — %(P)sutility/functional/logical_not_void.html
#include <functional>
#include <cstdio>
int main(){ std::logical_not<void> f; int* p = nullptr; printf("%d %d\\n", (int)f(p), (int)f(&p)); return 0; }"""),
("bind", "std::bind", "C++14", "std::bind 占位符与嵌套",
"""// std::bind (C++14) — %(P)sutility/functional/bind.html
#include <functional>
#include <cstdio>
int add(int a, int b, int c){ return a+b+c; }
int main(){ auto f = std::bind(add, 1, std::placeholders::_1, 3); printf("%d\\n", f(2)); return 0; }"""),
("bit-or", "std::bit_or", "C++14", "std::bit_or 函数对象",
"""// std::bit_or (C++14) — %(P)sutility/functional/bit_or.html
#include <functional>
#include <cstdio>
int main(){ std::bit_or<int> f; printf("%d %d\\n", f(3, 5), (int)std::bit_or<void>()(6, 3)); return 0; }"""),
("simd-mask", "simd_mask", "C++14", "std::experimental::simd_mask（TS 头 <experimental/simd>）",
"""// std::experimental::simd_mask (C++14) — %(P)sexperimental/simd/simd_mask.html
#include <experimental/simd>
#include <cstdio>
int main(){ std::experimental::native_simd<int> v(2);
  printf("%d\\n", (int)v[0]); return 0; }"""),
]
