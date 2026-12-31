STD = None
FEATURES = [
 dict(slug='01-experimental-simd-simd-mask', std='c++14', feature='std::experimental::simd_mask (probe)', paper='P0214R9', page='experimental/simd/simd mask', note='<experimental/simd> absent on all three; macro probe only', code=r"""#include <cstdio>
int main() {
#ifdef __cpp_lib_experimental_simd
    std::printf("simd=defined\n");
#else
    std::printf("simd=missing\n");
#endif
    return 0;
}
"""),
 dict(slug='02-iterator-data', std='c++14', feature='std::data (C++17 in C++14 mode probe)', paper='N4280', page='iterator/data', note='', code=r"""#include <iterator>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 3};
    std::printf("d=%d\n", *std::data(v));
    return 0;
}
"""),
 dict(slug='03-named-req-Clock', std='c++14', feature='Clock named requirement', paper='C++11', page='named req/Clock', note='', code=r"""#include <chrono>
#include <cstdio>
int main() {
    using C = std::chrono::steady_clock;
    C::time_point t = C::now();
    std::printf("period_ok=%d rep=%d\n", (int)(C::period::den > 0), (int)C::is_steady);
    (void)t;
    return 0;
}
"""),
 dict(slug='04-numeric-complex', std='c++14', feature='std::complex overview', paper='C++11', page='numeric/complex', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(3.0, 4.0);
    std::printf("abs=%.1f real=%.1f imag=%.1f\n", std::abs(z), z.real(), z.imag());
    return 0;
}
"""),
 dict(slug='05-numeric-complex-atanh', std='c++14', feature='std::atanh(complex)', paper='C++11', page='numeric/complex/atanh', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z(0.5, 0.0);
    std::complex<double> r = std::atanh(z);
    std::printf("%.4f %.4f\n", r.real(), std::abs(r.imag()) < 1e-12 ? 0.0 : r.imag());
    return 0;
}
"""),
 dict(slug='06-numeric-complex-complex', std='c++14', feature='std::complex constructors', paper='C++11', page='numeric/complex/complex', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> a = 2.0;
    std::complex<double> b(3.0, -1.0);
    std::complex<double> c = a + b;
    std::printf("%.1f %.1f\n", c.real(), c.imag());
    return 0;
}
"""),
 dict(slug='07-numeric-complex-operator', std='c++14', feature='std::complex::operator=', paper='C++11', page='numeric/complex/operator=', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> a(1.0, 2.0);
    a = 5.0;
    std::printf("%.1f %.1f\n", a.real(), a.imag());
    a = std::complex<double>(7.0, 8.0);
    std::printf("%.1f %.1f\n", a.real(), a.imag());
    return 0;
}
"""),
 dict(slug='08-numeric-complex-polar', std='c++14', feature='std::polar', paper='C++11', page='numeric/complex/polar', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z = std::polar(2.0, 0.0);
    std::printf("%.1f %.1f r=%.1f\n", z.real(), z.imag(), std::abs(z));
    return 0;
}
"""),
 dict(slug='09-numeric-complex-proj', std='c++14', feature='std::proj', paper='C++11', page='numeric/complex/proj', note='', code=r"""#include <complex>
#include <cstdio>
int main() {
    std::complex<double> z = std::proj(std::complex<double>(3.0, 4.0));
    std::printf("%.1f %.1f\n", z.real(), z.imag());
    return 0;
}
"""),
 dict(slug='10-numeric-ratio', std='c++14', feature='std::ratio', paper='C++11', page='numeric/ratio', note='', code=r"""#include <ratio>
#include <cstdio>
int main() {
    using R = std::ratio<2, 4>;          // reduces to 1/2
    using S = std::ratio_add<R, std::ratio<1, 2>>;
    std::printf("%ld/%ld add=%ld/%ld\n", (long)R::num, (long)R::den, (long)S::num, (long)S::den);
    std::printf("eq=%d\n", (int)std::ratio_equal<R, std::ratio<1, 2>>::value);
    return 0;
}
"""),
 dict(slug='11-string-basic-string-view-basic-string-view', std='c++14', feature='std::string_view constructor (C++17 in C++14 probe)', paper='N3921', page='string/basic string view/basic string view', note='', code=r"""#include <string_view>
#include <cstdio>
int main() {
    std::string_view sv("hello");
    std::printf("%d\n", (int)sv.size());
    return 0;
}
"""),
 dict(slug='12-string-basic-string-to-wstring', std='c++14', feature='std::stoi / std::to_string', paper='C++11', page='string/basic string/to wstring', note='', code=r"""#include <string>
#include <cstdio>
int main() {
    int a = std::stoi("42");
    std::string s = std::to_string(7);
    std::wstring w = std::to_wstring(8);
    std::printf("a=%d s=%s w=%d\n", a, s.c_str(), (int)w.size());
    return 0;
}
"""),
 dict(slug='13-thread-recursive-timed-mutex', std='c++14', feature='std::recursive_timed_mutex', paper='C++11', page='thread/recursive timed mutex', note='', code=r"""#include <mutex>
#include <chrono>
#include <cstdio>
int main() {
    std::recursive_timed_mutex m;
    bool a = m.try_lock_for(std::chrono::milliseconds(1));
    bool b = m.try_lock_for(std::chrono::milliseconds(1));   // recursive relock ok
    if (b) m.unlock();
    if (a) m.unlock();
    std::printf("a=%d b=%d\n", (int)a, (int)b);
    return 0;
}
"""),
 dict(slug='14-thread-shared-lock-swap2', std='c++14', feature='std::shared_lock / std::unique_lock swap', paper='C++14', page='thread/shared lock/swap2', note='', code=r"""#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    std::shared_lock<std::shared_mutex> a(m);
    std::shared_lock<std::shared_mutex> b;      // unowned
    swap(a, b);
    std::printf("a_owns=%d b_owns=%d\n", (int)a.owns_lock(), (int)b.owns_lock());
    return 0;
}
"""),
 dict(slug='15-thread-unique-lock', std='c++14', feature='std::unique_lock', paper='C++11', page='thread/unique lock', note='', code=r"""#include <mutex>
#include <cstdio>
int main() {
    std::mutex m;
    std::unique_lock<std::mutex> l(m);
    std::printf("owns=%d\n", (int)l.owns_lock());
    l.unlock();
    std::printf("after=%d\n", (int)l.owns_lock());
    l.lock();
    std::printf("relocked=%d\n", (int)l.owns_lock());
    return 0;
}
"""),
 dict(slug='16-types-is-polymorphic', std='c++14', feature='std::is_polymorphic', paper='C++11', page='types/is polymorphic', note='', code=r"""#include <type_traits>
#include <cstdio>
struct A { virtual void f() {} };
struct B {};
int main() {
    std::printf("a=%d b=%d i=%d\n", (int)std::is_polymorphic<A>::value, (int)std::is_polymorphic<B>::value, (int)std::is_polymorphic<int>::value);
    return 0;
}
"""),
 dict(slug='17-utility-functional-bind', std='c++14', feature='std::bind', paper='C++11', page='utility/functional/bind', note='', code=r"""#include <functional>
#include <cstdio>
int add(int a, int b, int c) { return a + b + c; }
int main() {
    auto f = std::bind(add, 1, std::placeholders::_1, 3);
    std::printf("%d\n", f(2));
    return 0;
}
"""),
 dict(slug='18-utility-functional-bit-or', std='c++14', feature='std::bit_or', paper='C++11', page='utility/functional/bit or', note='', code=r"""#include <functional>
#include <vector>
#include <numeric>
#include <cstdio>
int main() {
    std::vector<int> v{1, 2, 4};
    int r = std::accumulate(v.begin(), v.end(), 0, std::bit_or<int>());
    std::printf("%d\n", r);
    return 0;
}
"""),
 dict(slug='19-utility-functional-logical-not-void', std='c++14', feature='std::logical_not<void>', paper='N3421', page='utility/functional/logical not void', note='', code=r"""#include <functional>
#include <cstdio>
int main() {
    std::logical_not<void> n;
    std::printf("a=%d b=%d\n", (int)n(true), (int)n(34));
    return 0;
}
"""),
 dict(slug='20-utility-functional-logical-not-void-2', std='c++14', feature='std::logical_not<void> transparent', paper='N3421', page='utility/functional/logical not void', note='', code=r"""#include <functional>
#include <vector>
#include <algorithm>
#include <cstdio>
int main() {
    std::vector<bool> v{true, false, true};
    int c = std::count_if(v.begin(), v.end(), std::logical_not<void>());
    std::printf("c=%d\n", c);
    return 0;
}
"""),
]
