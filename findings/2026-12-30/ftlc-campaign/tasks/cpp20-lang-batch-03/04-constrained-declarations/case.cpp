#include <cstdio>
#include <type_traits>
// P1141R2 "Yet another approach for constrained declarations": trailing requires-clause.
// NOTE: C++20 final [dcl.decl]/5 forbids a requires-clause on a non-templated function
// (gcc/clang both reject it; see neg_false_nontemplate.cpp). The feature as shipped
// is exercised on templated (class-template member) functions.
template <typename T>
struct Box {
    T v;
    void show() const requires (sizeof(T) >= 4) { std::printf("big %d\n", (int)v); }
    void show() const requires (sizeof(T) < 4) { std::puts("small"); }
    void g() const requires std::is_integral_v<T> { std::puts("integral"); }
};
template <typename T> void f(T x) requires (sizeof(T) == 4) { std::printf("f4 %d\n", (int)x); }
template <typename T> void f(T x) requires (sizeof(T) != 4) { std::printf("fx %d\n", (int)x); }
int main() {
    Box<int> bi{7}; Box<char> bc{'a'};
    bi.show(); bi.g(); bc.show(); f(3); f('c');
    return 0;
}
