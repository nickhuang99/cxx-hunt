STD = None
FEATURES = [
 dict(slug='01-named-req-TimedMutex', std='c++17', feature='TimedMutex named requirement', paper='C++17', page='named req/TimedMutex', note='', code=r"""#include <mutex>
#include <chrono>
#include <cstdio>
int main() {
    std::timed_mutex m;
    bool a = m.try_lock_for(std::chrono::milliseconds(1));
    bool b = m.try_lock_until(std::chrono::steady_clock::now() + std::chrono::milliseconds(1));
    if (b) m.unlock();
    if (a) m.unlock();
    std::printf("a=%d b=%d\n", (int)a, (int)b);
    return 0;
}
"""),
 dict(slug='02-numeric', std='c++17', feature='<numeric> header: iota / gcd / lcm / inner_product', paper='C++17', page='numeric', note='', code=r"""#include <numeric>
#include <vector>
#include <cstdio>
int main() {
    std::vector<int> v(4);
    std::iota(v.begin(), v.end(), 1);
    std::printf("%d%d%d%d gcd=%d lcm=%d\n", v[0], v[1], v[2], v[3], std::gcd(12, 18), std::lcm(4, 6));
    return 0;
}
"""),
 dict(slug='03-numeric-valarray-deduction-guides', std='c++17', feature='std::valarray deduction guides', paper='P0433R2', page='numeric/valarray/deduction guides', note='', code=r"""#include <valarray>
#include <cstdio>
int main() {
    int arr[3] = {1, 2, 3};
    std::valarray v(arr, 3);
    std::printf("size=%d sum=%d\n", (int)v.size(), (int)v.sum());
    return 0;
}
"""),
 dict(slug='04-numeric-valarray-mask-array', std='c++17', feature='std::mask_array', paper='C++11', page='numeric/valarray/mask array', note='', code=r"""#include <valarray>
#include <cstdio>
int main() {
    std::valarray<int> v{1, 2, 3, 4};
    std::valarray<bool> m{true, false, true, false};
    std::valarray<int> r = v[m];
    std::printf("n=%d a=%d b=%d\n", (int)r.size(), r[0], r[1]);
    return 0;
}
"""),
 dict(slug='05-regex-basic-regex-deduction-guides', std='c++17', feature='std::basic_regex deduction guides', paper='P0433R2', page='regex/basic regex/deduction guides', note='', code=r"""#include <regex>
#include <string>
#include <cstdio>
int main() {
    std::basic_regex re(std::string("a+"));
    std::printf("match=%d\n", (int)std::regex_search(std::string("caaab"), re));
    return 0;
}
"""),
 dict(slug='06-regex-basic-regex-mark-count', std='c++17', feature='std::basic_regex::mark_count', paper='C++11', page='regex/basic regex/mark count', note='', code=r"""#include <regex>
#include <cstdio>
int main() {
    std::regex r("(a)(b(c))");
    std::regex plain("abc");
    std::printf("m=%d plain=%d\n", (int)r.mark_count(), (int)plain.mark_count());
    return 0;
}
"""),
 dict(slug='07-regex-basic-regex-swap2', std='c++17', feature='std::swap(basic_regex)', paper='C++11', page='regex/basic regex/swap2', note='', code=r"""#include <regex>
#include <cstdio>
int main() {
    std::regex a("x+"), b("y+");
    std::swap(a, b);
    std::printf("a_y=%d b_x=%d\n", (int)std::regex_match(std::string("yy"), a), (int)std::regex_match(std::string("xx"), b));
    return 0;
}
"""),
 dict(slug='08-regex-regex-match', std='c++17', feature='std::regex_match', paper='C++11', page='regex/regex match', note='', code=r"""#include <regex>
#include <string>
#include <cstdio>
int main() {
    std::string s = "abc123";
    std::regex r("([a-z]+)([0-9]+)");
    std::smatch m;
    bool ok = std::regex_match(s, m, r);
    std::printf("ok=%d g1=%s g2=%s\n", (int)ok, ok ? m[1].str().c_str() : "", ok ? m[2].str().c_str() : "");
    return 0;
}
"""),
 dict(slug='09-text', std='c++17', feature='<text_encoding> (C++26) — probe in C++17', paper='P1885R12', page='text', note='', code=r"""#include <cstdio>
int main() {
#ifdef __cpp_lib_text_encoding
    std::printf("text_encoding=defined\n");
#else
    std::printf("text_encoding=missing\n");
#endif
    return 0;
}
"""),
 dict(slug='10-thread-hardware-destructive-interference-size', std='c++17', feature='std::hardware_destructive_interference_size', paper='P0154R1', page='thread/hardware destructive interference size', note='', code=r"""#include <new>
#include <cstdio>
int main() {
    std::printf("positive=%d\n", (int)(std::hardware_destructive_interference_size > 0));
    return 0;
}
"""),
 dict(slug='11-thread-lock-guard', std='c++17', feature='std::lock_guard', paper='C++11', page='thread/lock guard', note='', code=r"""#include <mutex>
#include <cstdio>
std::mutex m;
int main() {
    { std::lock_guard<std::mutex> g(m); std::printf("locked\n"); }
    std::printf("unlocked_try=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
"""),
 dict(slug='12-thread-packaged-task-deduction-guides', std='c++17', feature='std::packaged_task deduction guides', paper='P0433R2', page='thread/packaged task/deduction guides', note='', code=r"""#include <future>
#include <cstdio>
int main() {
    std::packaged_task pt([](int x){ return x + 1; });   // deduces packaged_task<int(int)>
    auto f = pt.get_future();
    pt(41);
    std::printf("v=%d valid=%d\n", f.get(), (int)std::is_same<decltype(pt), std::packaged_task<int(int)>>::value);
    return 0;
}
"""),
 dict(slug='13-thread-packaged-task-uses-allocator', std='c++17', feature='std::uses_allocator<packaged_task>', paper='C++11', page='thread/packaged task/uses allocator', note='', code=r"""#include <future>
#include <memory>
#include <type_traits>
#include <cstdio>
int main() {
    std::printf("default=%d alloc=%d\n",
        (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int>>::value,
        (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<void>>::value);
    return 0;
}
"""),
 dict(slug='14-thread-recursive-mutex', std='c++17', feature='std::recursive_mutex', paper='C++11', page='thread/recursive mutex', note='', code=r"""#include <mutex>
#include <cstdio>
std::recursive_mutex m;
void rec(int n) { m.lock(); if (n > 0) rec(n - 1); m.unlock(); }
int main() {
    rec(3);
    std::printf("ok=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
"""),
 dict(slug='15-thread-scoped-lock', std='c++17', feature='std::scoped_lock', paper='P018486R1 / N4861', page='thread/scoped lock', note='', code=r"""#include <mutex>
#include <cstdio>
std::mutex m1, m2;
int main() {
    { std::scoped_lock l(m1, m2); std::printf("both\n"); }
    std::printf("rel1=%d rel2=%d\n", (int)m1.try_lock(), (int)m2.try_lock());
    m1.unlock(); m2.unlock();
    return 0;
}
"""),
 dict(slug='16-thread-shared-mutex', std='c++17', feature='std::shared_mutex', paper='N4508', page='thread/shared mutex', note='', code=r"""#include <shared_mutex>
#include <mutex>
#include <cstdio>
std::shared_mutex m;
int main() {
    { std::shared_lock<std::shared_mutex> l(m); std::printf("shared\n"); }
    { std::unique_lock<std::shared_mutex> l(m); std::printf("unique\n"); }
    std::printf("try=%d\n", (int)m.try_lock());
    m.unlock();
    return 0;
}
"""),
 dict(slug='17-types-byte', std='c++17', feature='std::byte', paper='P0298R3', page='types/byte', note='', code=r"""#include <cstddef>
#include <cstdio>
int main() {
    std::byte b{0x0F};
    std::byte c = b | std::byte(0x30);
    std::printf("c=%d shift=%d\n", (int)std::to_integer<int>(c), (int)std::to_integer<int>(c << 1));
    return 0;
}
"""),
 dict(slug='18-types-byte-2', std='c++17', feature='std::byte: to_integer / arithmetic', paper='P0298R3', page='types/byte', note='', code=r"""#include <cstddef>
#include <cstdio>
int main() {
    std::byte a{7}, b{2};
    std::byte x = a & b;
    std::printf("and=%d or=%d\n", (int)std::to_integer<int>(x), (int)std::to_integer<int>(a | b));
    return 0;
}
"""),
 dict(slug='19-types-climits-FLT-EVAL-METHOD', std='c++17', feature='FLT_EVAL_METHOD', paper='C11/C++11', page='types/climits/FLT EVAL METHOD', note='', code=r"""#include <cfloat>
#include <cstdio>
int main() {
    std::printf("known=%d\n", (int)(FLT_EVAL_METHOD == 0 || FLT_EVAL_METHOD == 1 || FLT_EVAL_METHOD == 2 || FLT_EVAL_METHOD == -1));
    std::printf("radix=%d\n", (int)(FLT_RADIX == 2));
    return 0;
}
"""),
 dict(slug='20-types-conjunction', std='c++17', feature='std::conjunction', paper='P0013R1', page='types/conjunction', note='', code=r"""#include <type_traits>
#include <cstdio>
template <class T> struct Always : std::true_type {};
template <class T> struct Never : std::false_type {};
int main() {
    std::printf("t=%d f=%d short=%d\n",
        (int)std::conjunction<std::true_type, std::true_type>::value,
        (int)std::conjunction<std::true_type, std::false_type>::value,
        (int)std::conjunction<Never<int>, std::true_type>::value);
    return 0;
}
"""),
]
