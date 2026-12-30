# -*- coding: utf-8 -*-
"""case snippets for atomic / chrono / thread / error / misc pages, -std=c++11 -O0."""
C = {}
M = {}


def add(page, title, why, code):
    C[page] = code.strip('\n') + '\n'
    M[page] = (title, why)


add('atomic/atomic/operator arith3', 'std::atomic<T>::operator&=, |=, ^=', 'C++11 atomic bitwise fetch ops on integral specialization', '''
#include <atomic>
#include <cstdio>
int main() {
    std::atomic<unsigned> x(0x0F);
    unsigned a = (x &= 0x07);
    unsigned b = (x |= 0x30);
    unsigned c = (x ^= 0x01);
    std::printf("a=%u b=%u c=%u final=%u\\n", a, b, c, x.load());
    return 0;
}
''')

add('atomic/atomic fetch min', 'std::atomic_fetch_min, std::atomic_fetch_min_explicit', 'P0497R2? (atomic_fetch_min was in C++26? check) probe for availability under -std=c++11', '''
#include <atomic>
#include <cstdio>
int main() {
    std::atomic<int> a(10);
    int old = std::atomic_fetch_min(a, 4);
    std::printf("old=%d new=%d\\n", old, a.load());
    return 0;
}
''')

add('keyword', 'C++ keywords', 'C++11 keywords as identifiers/operators: alignas/alignof, static_assert, thread_local, noexcept, decltype', '''
#include <cstdio>
struct alignas(16) A { int x; };
static_assert(alignof(A) >= 16, "over-aligned");
int main() {
    alignas(8) char buf[16];
    thread_local int t = 2;
    int y = 3;
    decltype(y) z = y + 1;
    auto lam = [](int a) noexcept { return a * 2; };
    std::printf("a=%d t=%d z=%d l=%d sz=%zu\\n", (int)alignof(A), t, z, lam(4), sizeof buf);
    return 0;
}
''')

add('chrono', 'Date and time utilities (chrono index page)', 'C++11 chrono core: duration arithmetic, steady_clock, time_point, duration_cast', '''
#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    milliseconds ms = milliseconds(1500);
    seconds s = duration_cast<seconds>(ms);
    time_point<steady_clock> t0 = steady_clock::now();
    time_point<steady_clock> t1 = t0 + milliseconds(5);
    std::printf("s=%ld tdiff=%ld\\n", (long)s.count(), (long)duration_cast<milliseconds>(t1 - t0).count());
    return 0;
}
''')

add('chrono/duration/operator arith4', 'operator+,-,*,/,% (std::chrono::duration)', 'C++11 duration arithmetic: +,-,*,/, modulo', '''
#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    milliseconds a(1000), b(250);
    milliseconds c = a + b;
    milliseconds d = a - b;
    milliseconds e = b * 3;
    milliseconds f = a / 4;
    milliseconds g = a % 300;
    std::printf("c=%ld d=%ld e=%ld f=%ld g=%ld\\n", (long)c.count(), (long)d.count(), (long)e.count(),
                (long)f.count(), (long)g.count());
    return 0;
}
''')

add('chrono/duration/operator cmp', 'operator==,!=,<,<=,>,>= (std::chrono::duration)', 'C++11 duration comparison across different units', '''
#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    seconds s(1);
    milliseconds ms(1000), ms2(1500);
    bool a = s == ms, b = s < ms2, c = ms2 > s, d = s != ms2;
    std::printf("a=%d b=%d c=%d d=%d\\n", (int)a, (int)b, (int)c, (int)d);
    return 0;
}
''')

add('chrono/duration/common type', 'std::common_type<std::chrono::duration>', 'C++11 common_type of two durations is the finer-period duration', '''
#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<seconds, milliseconds>::type CT;
    CT v = seconds(2) + milliseconds(500);
    std::printf("is_ms=%d v=%ld\\n", (int)std::is_same<CT, milliseconds>::value, (long)v.count());
    return 0;
}
''')

add('chrono/treat as floating point', 'std::chrono::treat_as_floating_point', 'C++11 trait: float/double durations are floating-point; int is not', '''
#include <chrono>
#include <cstdio>
int main() {
    bool a = std::chrono::treat_as_floating_point<double>::value;
    bool b = std::chrono::treat_as_floating_point<long long>::value;
    bool c = std::chrono::treat_as_floating_point<std::chrono::milliseconds::rep>::value;
    std::printf("a=%d b=%d c=%d\\n", (int)a, (int)b, (int)c);
    return 0;
}
''')

add('chrono/duration values', 'std::chrono::duration_values', 'C++11 duration_values::zero / min / max for a rep', '''
#include <chrono>
#include <cstdio>
int main() {
    long z = std::chrono::duration_values<long>::zero();
    long mn = std::chrono::duration_values<long>::min();
    long mx = std::chrono::duration_values<long>::max();
    std::printf("z=%ld min_lt=%d max_gt=%d\\n", z, (int)(mn < 0), (int)(mx > 0));
    return 0;
}
''')

add('chrono/time point/operator arith2', 'operator+, operator- (std::chrono::time_point)', 'C++11 time_point + duration / - duration / difference', '''
#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef system_clock C;
    time_point<C> t = time_point<C>() + seconds(10);
    time_point<C> u = t - milliseconds(2500);
    std::printf("eq=%d diff=%ld\\n", (int)(t > u), (long)duration_cast<milliseconds>(t - u).count());
    return 0;
}
''')

add('chrono/time point/operator cmp', 'operator==,!=,<,<=,>,>= (std::chrono::time_point)', 'C++11 time_point comparison across clocks with same epoch', '''
#include <chrono>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef system_clock C;
    time_point<C> a = time_point<C>() + seconds(1);
    time_point<C> b = time_point<C>() + milliseconds(1500);
    std::printf("lt=%d le=%d gt=%d eq=%d\\n", (int)(a < b), (int)(a <= b), (int)(b > a), (int)(a == b));
    return 0;
}
''')

add('chrono/time point/common type', 'std::common_type<std::chrono::time_point>', 'C++11 common_type of two time_points with different durations', '''
#include <chrono>
#include <type_traits>
#include <cstdio>
int main() {
    using namespace std::chrono;
    typedef std::common_type<time_point<system_clock, seconds>, time_point<system_clock, milliseconds> >::type CT;
    bool same = std::is_same<CT, time_point<system_clock, milliseconds> >::value;
    std::printf("same=%d\\n", (int)same);
    return 0;
}
''')

# ---------------- threads ----------------
add('thread/thread/swap2', 'std::swap(std::thread)', 'C++11 non-member swap of thread objects', '''
#include <thread>
#include <utility>
#include <cstdio>
int main() {
    std::thread a;
    std::thread b;
    using std::swap;
    swap(a, b);
    std::printf("joinable=%d %d\\n", (int)a.joinable(), (int)b.joinable());
    return 0;
}
''')

add('thread/shared mutex', 'std::shared_mutex', 'C++17 shared_mutex under -std=c++11: must be absent (unless FTM guard)', '''
#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    m.lock();
    int v = 1;
    m.unlock();
    std::printf("v=%d\\n", v);
    return 0;
}
''')

add('thread/scoped lock', 'std::scoped_lock', 'C++17 scoped_lock under -std=c++11: must be absent', '''
#include <mutex>
#include <cstdio>
int main() {
    std::mutex m1, m2;
    std::scoped_lock lk(m1, m2);
    std::printf("ok\\n");
    return 0;
}
''')

add('thread/unique lock/swap2', 'std::swap(std::unique_lock)', 'C++11 non-member swap of unique_lock', '''
#include <mutex>
#include <utility>
#include <cstdio>
int main() {
    std::mutex m;
    std::unique_lock<std::mutex> a(m);
    std::unique_lock<std::mutex> b;
    using std::swap;
    swap(a, b);
    std::printf("a=%d b=%d\\n", (int)a.owns_lock(), (int)b.owns_lock());
    b.unlock();
    return 0;
}
''')

add('thread/promise/swap2', 'std::swap(std::promise)', 'C++11 non-member swap of promise: shared state exchanged', '''
#include <future>
#include <utility>
#include <cstdio>
int main() {
    std::promise<int> a, b;
    a.set_value(1);
    b.set_value(2);
    using std::swap;
    swap(a, b);
    std::printf("a=%d b=%d\\n", a.get_future().get(), b.get_future().get());
    return 0;
}
''')

add('thread/promise/uses allocator', 'std::uses_allocator<std::promise>', 'C++11 uses_allocator<promise, Alloc> is true', '''
#include <future>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::promise<int>, std::allocator<int> >::value;
    bool f = std::uses_allocator<std::promise<int>, int>::value;
    std::promise<int> p(std::allocator_arg, std::allocator<int>());
    p.set_value(1);
    std::printf("t=%d f=%d\\n", (int)t, (int)f);
    return 0;
}
''')

add('thread/packaged task/swap2', 'std::swap(std::packaged_task)', 'C++11 non-member swap of packaged_task', '''
#include <future>
#include <utility>
#include <cstdio>
int main() {
    std::packaged_task<int()> a([]() { return 1; });
    std::packaged_task<int()> b([]() { return 2; });
    using std::swap;
    swap(a, b);
    a();
    std::printf("done\\n");
    return 0;
}
''')

add('thread/packaged task/uses allocator', 'std::uses_allocator<std::packaged_task>', 'C++11 uses_allocator<packaged_task> trait', '''
#include <future>
#include <memory>
#include <cstdio>
int main() {
    bool t = std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value;
    bool f = std::uses_allocator<std::packaged_task<int()>, int>::value;
    std::printf("t=%d f=%d\\n", (int)t, (int)f);
    return 0;
}
''')

add('thread/future errc/make error code', 'std::make_error_code(std::future_errc)', 'C++11 future_errc -> error_code', '''
#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::future_errc::broken_promise);
    std::printf("v=%d cat=%d\\n", ec.value(), (int)(ec.category() == std::future_category()));
    return 0;
}
''')

add('thread/future errc/make error condition', 'std::make_error_condition(std::future_errc)', 'C++11 future_errc -> error_condition', '''
#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::future_errc::future_already_retrieved);
    std::printf("v=%d eq=%d\\n", ec.value(),
                (int)(ec == std::make_error_code(std::future_errc::future_already_retrieved)));
    return 0;
}
''')

add('thread/future errc/is error code enum', 'std::is_error_code_enum<std::future_errc>', 'C++11 trait specialization true for future_errc', '''
#include <future>
#include <system_error>
#include <cstdio>
int main() {
    std::error_code ec = std::future_errc::broken_promise;
    std::printf("t=%d v=%d\\n", (int)std::is_error_code_enum<std::future_errc>::value, ec.value());
    return 0;
}
''')

add('thread/thread/id/hash', 'std::hash<std::thread::id>', 'C++11 hash of thread::id; same id -> same hash', '''
#include <thread>
#include <functional>
#include <cstdio>
int main() {
    std::hash<std::thread::id> h;
    std::thread::id a = std::this_thread::get_id();
    std::thread::id b = a;
    std::printf("same=%d eq=%d\\n", (int)(h(a) == h(b)), (int)(a == b));
    return 0;
}
''')

add('identifier with special meaning/module', 'identifier with special meaning: module (since C++20)', 'module keyword is C++20: a variable named module is valid in C++11 and is NOT a keyword', '''
#include <cstdio>
int main() {
    int module = 7;
    std::printf("module=%d\\n", module);
    return 0;
}
''')

# ---------------- diagnostics / error ----------------
add('error/uncaught exception', 'std::uncaught_exception, std::uncaught_exceptions', 'C++11 uncaught_exception() inside/outside a destructor during unwind; uncaught_exceptions is C++17', '''
#include <exception>
#include <cstdio>
struct G {
    int& flag;
    G(int& f) : flag(f) {}
    ~G() { flag = (int)std::uncaught_exception(); }
};
int main() {
    int during = 0, outside = 0;
    { G g(outside); }
    try { G g(during); throw 1; } catch (int) {}
    std::printf("during=%d outside=%d\\n", during, outside);
    return 0;
}
''')

add('error', 'Diagnostics library (index page)', 'C++11 exception facilities: exception_ptr, current_exception, rethrow_exception, nested_exception', '''
#include <exception>
#include <cstdio>
int main() {
    std::exception_ptr ep;
    try { throw 42; } catch (...) { ep = std::current_exception(); }
    int v = 0;
    try { std::rethrow_exception(ep); } catch (int x) { v = x; }
    std::printf("v=%d has=%d\\n", v, (int)(ep != nullptr));
    return 0;
}
''')

add('header/cerrno', 'Standard library header <cerrno>', 'C++11 <cerrno> exposes errno macros (EPERM/EDOM/ERANGE) and errno lvalue', '''
#include <cerrno>
#include <cstdio>
int main() {
    errno = 0;
    int e = errno;
    std::printf("e=%d edom=%d erange=%d perm_nonzero=%d\\n", e, EDOM, ERANGE, (int)(EPERM != 0));
    return 0;
}
''')

add('error/error code/is error code enum', 'std::is_error_code_enum', 'C++11 trait specialization: true for a user enum specialized in std; error_code constructible from it', '''
#include <system_error>
#include <cstdio>
enum class MyE { bad = 1 };
namespace std { template <> struct is_error_code_enum<MyE> : true_type {}; }
int main() {
    std::printf("t=%d primary=%d\\n", (int)std::is_error_code_enum<MyE>::value,
                (int)std::is_error_code_enum<int>::value);
    return 0;
}
''')

add('error/errc/make error code', 'std::make_error_code(std::errc)', 'C++11 make_error_code(errc) generic category', '''
#include <system_error>
#include <cerrno>
#include <cstdio>
int main() {
    std::error_code ec = std::make_error_code(std::errc::invalid_argument);
    std::printf("v=%d eq_einval=%d cat=%s\\n", ec.value(), (int)(ec.value() == EINVAL),
                ec.category().name());
    return 0;
}
''')

add('error/errc/make error condition', 'std::make_error_condition(std::errc)', 'C++11 make_error_condition(errc)', '''
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::make_error_condition(std::errc::no_such_file_or_directory);
    std::printf("v=%d msg_nonempty=%d\\n", ec.value(), (int)!ec.message().empty());
    return 0;
}
''')

add('error/errc/is error condition enum', 'std::is_error_condition_enum<std::errc>', 'C++11 trait specialization for errc; errc converts to error_condition', '''
#include <system_error>
#include <cstdio>
int main() {
    std::error_condition ec = std::errc::permission_denied;
    std::printf("t=%d v=%d\\n", (int)std::is_error_condition_enum<std::errc>::value, ec.value());
    return 0;
}
''')

add('error/terminate handler', 'std::terminate_handler', 'C++11 get/set terminate_handler; custom handler invoked by std::terminate', '''
#include <exception>
#include <cstdlib>
#include <cstdio>
static void on_term() { std::printf("handler\\n"); std::_Exit(0); }
int main() {
    std::terminate_handler old = std::set_terminate(on_term);
    std::printf("old_nonnull=%d cur=%d\\n", (int)(old != 0), (int)(std::get_terminate() == on_term));
    std::terminate();
    return 0;
}
''')

add('error/error code/hash', 'std::hash<std::error_code>', 'C++11 hash<error_code>: equal codes hash equal; only defined since C++11/17? check', '''
#include <system_error>
#include <functional>
#include <cstdio>
int main() {
    std::error_code a = std::make_error_code(std::errc::bad_address);
    std::error_code b = a;
    std::hash<std::error_code> h;
    std::printf("eq=%d same_hash=%d\\n", (int)(a == b), (int)(h(a) == h(b)));
    return 0;
}
''')

