// 13-pointer_traits_to_address — std::pointer_traits<Ptr>::to_address / std::to_address  (P0653R2)
// -std=c++20 -O0 three-way: ftlc 0.5.5 / gcc 16.2.0 / clang 23.1.7
#include <memory>
#include <cstdio>
#include <cstddef>
static int ptoa_calls = 0, arrow_calls = 0;
template<class T> struct Fancy {
    T* p;
    using element_type = T;
    using difference_type = std::ptrdiff_t;
    T* operator->() const { ++arrow_calls; return p; }
};
namespace std {
template<class T> struct pointer_traits<Fancy<T>> {
    using element_type = T; using difference_type = std::ptrdiff_t; using pointer = Fancy<T>;
    template<class U> using rebind = Fancy<U>;
    static pointer pointer_to(T& r) { return pointer{&r}; }
    static T* to_address(const pointer& f) noexcept { ++ptoa_calls; return f.p; }
};
}
struct OnlyArrow { int* p; int* operator->() const { ++arrow_calls; return p; } };
int main() {
    int a[3] = {1,2,3};
    Fancy<int> f{a};
    int* r1 = std::to_address(f);
    int* r2 = std::pointer_traits<Fancy<int>>::to_address(f);
    int* r3 = std::to_address(a);
    OnlyArrow o{a};
    int* r4 = std::to_address(o);
    std::printf("r=%d,%d,%d,%d ptoa=%d arrow=%d\n", (int)(r1==a), (int)(r2==a), (int)(r3==a), (int)(r4==a), ptoa_calls, arrow_calls);
    static_assert(noexcept(std::to_address(a)));
}
