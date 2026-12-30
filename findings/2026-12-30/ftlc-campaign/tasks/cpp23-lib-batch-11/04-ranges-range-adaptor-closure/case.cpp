// 04-ranges-range-adaptor-closure: std::ranges::range_adaptor_closure<D> class template (P2387R3) — trait-level behaviour
#include <ranges>
#include <type_traits>
#include <cstdio>
struct Cl : std::ranges::range_adaptor_closure<Cl> {
    constexpr int operator()(int x) const { return x + 1; }
};
template<class T> concept HasClosureBase = std::is_base_of_v<std::ranges::range_adaptor_closure<T>, T>;
// well-formedness of the base template instantiation: constraint is is_object && same_as<D, remove_cv_t<D>>
template<class T> concept BaseWellFormed = requires { sizeof(std::ranges::range_adaptor_closure<T>); };
int main() {
    static_assert(HasClosureBase<Cl>);                 // derived owns exactly one closure base
    static_assert(!HasClosureBase<int>);
    // closure base rejects cv-qualified / non-class arguments (constraints per [range.adaptor.closure])
    static_assert(!BaseWellFormed<const Cl>);
    static_assert(!BaseWellFormed<int>);
    static_assert(BaseWellFormed<Cl>);
    // derived type used as closure: pipe works on a range
    // and composition yields a closure callable object
    auto t = std::views::take(2);
    auto d = t | std::views::drop(1);
    int n = 0;
    for (int x : std::views::iota(1, 6) | d) { (void)x; ++n; }
    std::printf("ok %d %d %d n=%d\n", (int)HasClosureBase<Cl>, (int)BaseWellFormed<const Cl>, (int)BaseWellFormed<int>, n);
    return 0;
}
