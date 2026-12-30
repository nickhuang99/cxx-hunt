// 20-to_address — std::to_address (C++20, P0653R2; constexpr since C++20)
// Why: get the raw pointer from a fancy pointer without forming a reference to the
// pointed-to object (works for pointer-like types with operator-> but no operator*).
#include <memory>
#include <cstdio>
#include <type_traits>

struct Fancy {
    int* p;
    using element_type = int;
    using difference_type = std::ptrdiff_t;
    int* operator->() const noexcept { return p; }
    // deliberately NO operator* : to_address must still work
};

struct TraitFancy {
    int* p;
};
namespace std {
template<> struct pointer_traits<TraitFancy> {
    using pointer = TraitFancy;
    using element_type = int;
    using difference_type = std::ptrdiff_t;
    template <class U> using rebind = TraitFancy;
    static int* to_address(const TraitFancy& f) noexcept { return f.p; }
};
};

int main() {
    int a[3] = {1, 2, 3};
    // raw pointer overload
    static_assert(std::is_same_v<decltype(std::to_address(a)), int*>);
    std::printf("raw=%d\n", *std::to_address(a));
    // fancy pointer with operator->
    Fancy f{a};
    int* q = std::to_address(f);
    std::printf("fancy=%d same=%d\n", *q, (int)(q == a));
    // pointer_traits::to_address path
    TraitFancy tf{a + 1};
    std::printf("trait=%d\n", *std::to_address(tf));
    // constexpr on raw pointer (static storage is addressable in constant expressions)
    static constexpr int carr[3] = {4, 5, 6};
    static_assert(std::to_address(carr) == carr);
    std::printf("ce=%d\n", *std::to_address(carr));
    // nullptr raw pointer: well-formed, returns nullptr
    int* np = std::to_address(static_cast<int*>(nullptr));
    std::printf("null=%d\n", (int)(np == nullptr));
    // std::unique_ptr is not pointer-like here (operator* exists); std::addressof works too
    std::unique_ptr<int[]> up(new int[2]{7, 8});
    std::printf("uniq=%d\n", *std::to_address(up.get()));
    // fancy pointer wrappers: std::pointer_traits specialization on a std::unique_ptr-like?
    // check std::to_address(fancy-by-value) is noexcept
    static_assert(noexcept(std::to_address(f)));
    std::printf("ok\n");
}
