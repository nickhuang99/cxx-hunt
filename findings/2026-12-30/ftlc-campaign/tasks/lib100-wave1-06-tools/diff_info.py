# -*- coding: utf-8 -*-
"""DEFF faces: per unique page -> (repro_min.cpp, dedup-search.txt, issue-draft.md, verdict note)."""

PROTECTED_REPRO = '''// [class.protected] 11.4/1: a protected member may only be accessed through an object of the
// derived class (or a class derived from it), not through a base-typed glvalue.
// gcc/clang reject; ftlc accepts.
#include <sstream>
#include <cstdio>
struct D : std::istream {
    D() : std::istream(0) {}
    void assign(std::istream&& o) { static_cast<std::istream&>(*this) = std::move(o); }
};
int main() {
    std::istringstream a("1");
    D d;
    d.assign(std::move(a));
    std::printf("ok=%d\\n", (int)d.good());
    return 0;
}
'''

PROTECTED_USER_REPRO = '''// same rule with a USER class (no library involved): ftlc also accepts this
struct B { protected: void f() {} };
struct D : B { void g(B& o) { static_cast<B&>(o).f(); } };
int main() { B b; D d; d.g(b); return 0; }
'''

GET_T_REPRO_TUPLE = '''// std::get<T>(tuple) is C++14 (N3421); under -std=c++11 gcc/clang reject, ftlc accepts
#include <tuple>
#include <cstdio>
int main() {
    std::tuple<int, double> t(1, 2.5);
    double d = std::get<double>(t);
    std::printf("%.1f\\n", d);
    return 0;
}
'''

GET_T_REPRO_PAIR = '''// std::get<T>(pair) is C++14 (N3421); under -std=c++11 gcc/clang reject, ftlc accepts
#include <utility>
#include <cstdio>
int main() {
    std::pair<int, double> p(1, 2.5);
    double d = std::get<double>(p);
    std::printf("%.1f\\n", d);
    return 0;
}
'''

STRING_VIEW_REPRO = '''// <string_view> / std::string_view is C++17 (P0254R2); under -std=c++11 gcc/clang reject, ftlc accepts
#include <string_view>
#include <cstdio>
int main() {
    std::string_view v("abc");
    std::printf("%zu\\n", v.size());
    return 0;
}
'''

SHARED_MUTEX_REPRO = '''// <shared_mutex> / std::shared_mutex is C++17 (P0152R1); under -std=c++11 gcc/clang reject, ftlc accepts
#include <shared_mutex>
#include <cstdio>
int main() {
    std::shared_mutex m;
    m.lock(); m.unlock();
    std::printf("ok\\n");
    return 0;
}
'''

SCOPED_LOCK_REPRO = '''// std::scoped_lock is C++17 (P0156R2); under -std=c++11 gcc/clang reject, ftlc accepts
#include <mutex>
#include <cstdio>
int main() {
    std::mutex a, b;
    std::scoped_lock lk(a, b);
    std::printf("ok\\n");
    return 0;
}
'''

PACKAGED_ALLOC_REPRO = '''// std::uses_allocator<std::packaged_task<R>, Alloc> is true_type since C++11 (removed in C++17,
// P0591R4? no: cppreference "since C++11 (removed in C++17)"); gcc/clang report t=1, ftlc t=0.
#include <future>
#include <memory>
#include <cstdio>
int main() {
    std::printf("t=%d\\n", (int)std::uses_allocator<std::packaged_task<int()>, std::allocator<int> >::value);
    return 0;
}
'''

DIFF = {
    'io/basic istream/operator=': dict(
        repro=PROTECTED_REPRO,
        extra={'repro_user_class.cpp': PROTECTED_USER_REPRO},
        family='protected-through-base-object',
        note='case 直接 DIFF：gcc/clang 拒（protected 成员只能经派生类对象访问，[class.protected]）、ftlc 接受(0 并运行 ok=1) → 与 #1516（嵌入式库类访问检查被跳过）关联但不同面：用户类同样复现 → 新候选 issue-draft.md',
        reason='[class.protected] access through a base-typed object is accepted',
        ref='C++11 [class.protected]/1 (N3337 11.4/1); cppreference io/basic_istream/operator= (protected member)',
        draft_title='C++11: protected member access through a static_cast<Base&> object is accepted ([class.protected] violation)',
        dedup='protected -> 9 hits, only #54 (alias template, unrelated) and #1516 (embedded-library access check skipped, related family, different face: here [class.protected] object-restriction on a base-typed glvalue, also reproduces with a user class). static_cast protected -> 0. protected member static_cast -> 0.',
    ),
    'io/basic iostream/operator=': dict(
        repro=PROTECTED_REPRO.replace('std::istream', 'std::iostream').replace('std::istringstream a("1")', 'std::stringstream a'),
        extra={'repro_user_class.cpp': PROTECTED_USER_REPRO},
        family='protected-through-base-object',
        note='case 直接 DIFF：gcc/clang 拒（protected 成员经 base-typed 对象访问，[class.protected]）、ftlc 接受(0 并运行 ok=1) → 同 istream/operator= 候选（同一 [class.protected] 缺陷面），见其 issue-draft.md',
        reason='[class.protected] access through a base-typed object is accepted (iostream face)',
        ref='C++11 [class.protected]/1; cppreference io/basic_iostream/operator= (protected member)',
        draft_title=None,
        dedup='same candidate as io/basic_istream/operator= (protected-through-base-object); protected -> 9 hits (#54 alias template, #1516 embedded-library face); 0 hits for the [class.protected] object restriction.',
    ),
    'utility/tuple/get': dict(
        repro=GET_T_REPRO_TUPLE,
        extra={},
        family='get-T-cxx14-leak',
        note='case 正例（get<0>/tie）三方一致；probe repro_min（std::get<T>(tuple)，C++14 N3421）在 -std=c++11 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 2.5) → 新候选 issue-draft.md',
        reason='C++14 std::get<T>(tuple) accepted under -std=c++11',
        ref='N3421 (C++14 std::get<T>); cppreference utility/tuple/get (overload (2) since C++14)',
        draft_title='C++11: C++14 std::get<T>(tuple) / std::get<T>(pair) are accepted under -std=c++11',
        dedup='get<T> -> 200+ noisy hits (none about get by type); "get by type tuple" -> 4 (#1085/#1273/#1265/#701 none matches); tuple get type -> none. 0 hits for the C++14 get<T> leak.',
    ),
    'utility/pair/get': dict(
        repro=GET_T_REPRO_PAIR,
        extra={},
        family='get-T-cxx14-leak',
        note='case 正例（get<0>/get<1>）三方一致；probe repro_min（std::get<T>(pair)，C++14 N3421）在 -std=c++11 下 gcc/clang 拒(1/1)、ftlc 接受(0 并运行 2.5) → 同 tuple/get 候选（同一 N3421 缺陷面），见其 issue-draft.md',
        reason='C++14 std::get<T>(pair) accepted under -std=c++11',
        ref='N3421 (C++14 std::get<T>); cppreference utility/pair/get (overload (2) since C++14)',
        draft_title=None,
        dedup='same candidate as utility/tuple/get (get-T-cxx14-leak); 0 hits for the C++14 get<T> leak.',
    ),
    'io/basic istringstream/view': dict(
        repro=STRING_VIEW_REPRO,
        extra={},
        family='cxx17-string_view-under-cxx11',
        note='case 直接 DIFF：gcc/clang 拒（std::string_view 是 C++17，-std=c++11 下 <string_view> 不存在）、ftlc 接受(0 并运行 v=abc) → 新候选 issue-draft.md（版本门缺失，同族 #1233/#1329/#1365/#1371/#1494）',
        reason='C++17 std::string_view / view() accepted under -std=c++11',
        ref='P0254R2 (<string_view>, C++17); P0408R7 (basic_istringstream::view(), C++20); cppreference io/basic_istringstream/view (since C++20)',
        draft_title='C++11: C++17 std::string_view (and C++20 basic_istringstream::view) are accepted under -std=c++11 (version gate missing)',
        dedup='string_view C++11 -> 1 (#66 -Winclude unused headers, unrelated); string_view -> 36 hits: #1371 (C++17 accepts C++20 string_view ctor family), #1233/#1329/#1365/#1373/#1494 are the C++17->newer leak family; none is "-std=c++11 accepts std::string_view". New candidate.',
    ),
    'io/basic stringstream/view': dict(
        repro=STRING_VIEW_REPRO,
        extra={},
        family='cxx17-string_view-under-cxx11',
        note='case 直接 DIFF：gcc/clang 拒（std::string_view 是 C++17，-std=c++11 无 <string_view>）、ftlc 接受(0 并运行 v=xy) → 同 istringstream/view 候选（同族），见其 issue-draft.md',
        reason='C++17 std::string_view / view() accepted under -std=c++11 (stringstream face)',
        ref='P0254R2; P0408R7; cppreference io/basic_stringstream/view (since C++20)',
        draft_title=None,
        dedup='same candidate as io/basic_istringstream/view (cxx17-string_view-under-cxx11); 0 hits for "-std=c++11 accepts string_view".',
    ),
    'thread/shared mutex': dict(
        repro=SHARED_MUTEX_REPRO,
        extra={},
        family='cxx17-shared_mutex-under-cxx11',
        note='case 直接 DIFF：gcc/clang 拒（std::shared_mutex 是 C++17，-std=c++11 无 <shared_mutex>）、ftlc 接受(0 并运行 v=1) → 新候选 issue-draft.md（版本门缺失）',
        reason='C++17 std::shared_mutex accepted under -std=c++11',
        ref='P0152R1 (<shared_mutex>, C++17); cppreference thread/shared_mutex (since C++17)',
        draft_title='C++11: C++17 std::shared_mutex and std::scoped_lock are accepted under -std=c++11 (version gate missing)',
        dedup='shared_mutex -> 1 hit (#701 FTM macros, unrelated); shared_mutex C++11 -> 0; shared_mutex accepts -> 0; version gate c++11 -> 3 (#1494 C++11 accepts C++20/C++17 unordered_set members — related family, different feature). New candidate.',
    ),
    'thread/scoped lock': dict(
        repro=SCOPED_LOCK_REPRO,
        extra={},
        family='cxx17-shared_mutex-under-cxx11',
        note='case 直接 DIFF：gcc/clang 拒（std::scoped_lock 是 C++17，-std=c++11 无）、ftlc 接受(0 并运行 ok) → 新候选 issue-draft.md（版本门缺失）',
        reason='C++17 std::scoped_lock accepted under -std=c++11',
        ref='P0156R2 (std::scoped_lock, C++17); cppreference thread/scoped_lock (since C++17)',
        draft_title=None,
        dedup='scoped_lock -> 1 hit (#1545 C++23 overloaded address-of, unrelated); scoped_lock C++11 -> 0; 0 hits for the C++11 leak.',
    ),
    'thread/packaged task/uses allocator': dict(
        repro=PACKAGED_ALLOC_REPRO,
        extra={},
        family='uses_allocator-packaged_task',
        note='case 直接 DIFF（编译都过，run 输出不同）：gcc/clang t=1 f=1、ftlc t=0 f=0 → std::uses_allocator<std::packaged_task<R>, Alloc> 的 true_type 特化在 -std=c++11 下缺失（C++11 存在、C++17 移除）→ 新候选 issue-draft.md',
        reason='std::uses_allocator<std::packaged_task<R>, Alloc> is false in -std=c++11 (should be true_type until C++17)',
        ref='C++11 [futures.task] / cppreference thread/packaged_task/uses_allocator: specialization : true_type, since C++11 (removed in C++17)',
        draft_title='C++11: std::uses_allocator<std::packaged_task<R>, Alloc> is false under -std=c++11 (specialization missing; true_type until C++17)',
        dedup='uses_allocator -> 2 (#1361 flat_* containers, #1390 scoped_allocator_adaptor string; unrelated); packaged_task uses_allocator -> 0; uses_allocator promise -> 1 (#1361). 0 hits.',
    ),
}

# keep repro strings readable: turn literal \\n in printf back into \n (Python source escaping above used '\\n')
for k, v in DIFF.items():
    v['repro'] = v['repro'].replace('\\\\n', '\\n')
    v['extra'] = {kk: vv.replace('\\\\n', '\\n') for kk, vv in v['extra'].items()}
