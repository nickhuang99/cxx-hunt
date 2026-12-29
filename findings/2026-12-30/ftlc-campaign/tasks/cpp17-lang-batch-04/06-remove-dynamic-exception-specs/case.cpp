// FTLC C++17 language batch-04 · 06 Removing dynamic exception specifications (P0003R5, [except.spec])
// Why: `throw(T)` dynamic exception specifications were a run-time cost and were deprecated in
//      C++11; C++17 removes them entirely (only noexcept / noexcept(expr) / throw() remain).
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/except_spec.html
//               "Dynamic exception specification (until C++17)" / "(deprecated in C++11) (removed in C++17)"
// This case exercises what REMAINS in C++17: noexcept as part of the function type (P0012R1,
// __cpp_noexcept_function_type), noexcept(expr) computed from a trait, and throw() (still valid,
// deprecated, equivalent to noexcept(true)).
#include <cstdio>
#include <type_traits>

#if !defined(__cpp_noexcept_function_type) || __cpp_noexcept_function_type < 201510L
#error "__cpp_noexcept_function_type (201510L) missing"
#endif

void may_throw() {}
void no_throw() noexcept {}
void old_style() throw() {}  // throw() is NOT a dynamic exception spec: == noexcept(true)

void takes_plain(void (*)()) { std::printf("takes_plain\n"); }
void takes_noexcept(void (*)() noexcept) { std::printf("takes_noexcept\n"); }

template <class F>
constexpr bool is_noexcept = noexcept(std::declval<F>()());

int main() {
    // noexcept is part of the type: void() and void() noexcept are different types (P0012R1)
    static_assert(!std::is_same<void (*)(), void (*)() noexcept>::value, "distinct function types");
    static_assert(std::is_same<void (*)(), decltype(&may_throw)>::value, "may_throw type");
    static_assert(std::is_same<void (*)() noexcept, decltype(&no_throw)>::value, "no_throw type");
    // throw() is equivalent to noexcept(true) -> same type as a noexcept function
    static_assert(std::is_same<void (*)() noexcept, decltype(&old_style)>::value, "throw() == noexcept");
    // function pointer conversion: void(*)() noexcept -> void(*)() is allowed (since C++17)
    void (*p)() = &no_throw;  // noexcept fn pointer converts to potentially-throwing fn pointer
    p();
    takes_plain(&no_throw);   // OK (implicit conversion to plain)
    takes_noexcept(&no_throw);

    // noexcept(expr) from a trait (conditional noexcept)
    std::printf("noexcept %d %d %d\n", (int)noexcept(may_throw()), (int)noexcept(no_throw()),
                (int)noexcept(old_style()));
    // A throwing function inside a noexcept function -> terminate at run time
    std::printf("types %d %d\n", (int)is_noexcept<decltype(may_throw)>, (int)is_noexcept<decltype(no_throw)>);

    // exception still works: throw / catch unaffected by removal of dynamic specs
    try {
        throw 42;
    } catch (int v) {
        std::printf("caught %d\n", v);
    }
    return 0;
}
