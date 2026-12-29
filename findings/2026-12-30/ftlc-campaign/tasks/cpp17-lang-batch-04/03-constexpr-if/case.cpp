// FTLC C++17 language batch-04 · 03 constexpr if (P0292R2, [stmt.if]/2-3)
// Why: compile-time branch selection in templates: the discarded statement is not instantiated,
//      so one generic function can hold type-specific code (and invalid-for-other-T code).
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/language/if.html (Constexpr if, since C++17)
#include <cstdio>

#if !defined(__cpp_if_constexpr) || __cpp_if_constexpr < 201606L
#error "__cpp_if_constexpr (201606L) missing"
#endif

template <class T> struct is_ptr { static constexpr bool value = false; };
template <class T> struct is_ptr<T*> { static constexpr bool value = true; };
template <class T> constexpr bool is_ptr_v = is_ptr<T>::value;

// cppreference's get_value: discarded return statement does not participate in return type deduction
template <class T>
auto get_value(T t) {
    if constexpr (is_ptr_v<T>)
        return *t;  // deduces T -> int for int*
    else
        return t;
}

// discarded statement would be ill-formed for T = int (no operator->); must not be instantiated
template <class T>
int member_or_zero(T t) {
    if constexpr (is_ptr_v<T>)
        return sizeof(*t);
    else
        return sizeof(t) * 10;
}

// nested if constexpr: else-if chain
template <class T>
int classify() {
    if constexpr (is_ptr_v<T>)
        return 1;
    else if constexpr (sizeof(T) == 4)
        return 2;
    else if constexpr (sizeof(T) == 8)
        return 3;
    else
        return 4;
}

// discarded statement may ODR-use an UNDEFINED variable (cppreference example)
extern int undefined_var;
int f() {
    if constexpr (true)
        return 0;
    else if (undefined_var)
        return undefined_var;
    else
        return -undefined_var;
}

// constexpr if inside a lambda inside a template (condition stays value-dependent)
template <class T>
int lam() {
    auto l = [](auto p) {
        if constexpr (sizeof(p) == sizeof(T))
            return 1;
        else
            return 0;
    };
    return l(0) * 10 + l(0L);
}

int main() {
    int i = 5;
    int* p = &i;
    std::printf("get_value %d %d\n", get_value(i), get_value(p));
    std::printf("member_or_zero %d %d\n", member_or_zero(p), member_or_zero(i));
    std::printf("classify %d %d\n", classify<int*>(), classify<int>());
    std::printf("classify2 %d %d\n", classify<char>(), classify<long long>());
    std::printf("odr_undef %d\n", f());
    std::printf("lambda %d\n", lam<int>());

    // non-template if constexpr over a constant condition: discarded branch not executed
    int counter = 0;
    if constexpr (sizeof(int) == 4) {
        counter += 7;
    } else {
        counter += 100;
    }
    std::printf("const_branch %d\n", counter);
    return 0;
}
