// P2493R0: feature-test macro __cpp_concepts adjusted to 202002L (DR against C++20)
#include <cstdio>
#if defined(__cpp_concepts)
#define V __cpp_concepts
#else
#error "__cpp_concepts is not defined"
#endif

template <class T> concept Addable = requires(T t) { t + t; };
template <class T> constexpr bool has_type = requires { typename T::type; };
template <class T> requires Addable<T> constexpr int add(T a, T b) { return a + b; }
struct S { using type = int; };

int main() {
    std::printf("__cpp_concepts=%ld Addable<int>=%d has_type<S>=%d add=%d\n",
                (long)V, (int)Addable<int>, (int)has_type<S>, add(2, 3));
    return 0;
}
