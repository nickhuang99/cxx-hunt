// range_adaptor_closure<D> must reject cv-qualified / non-class D: requires is_class_v<D> && same_as<D, remove_cv_t<D>>
// [range.adaptor.object] synopsis (C++23 / P2387R3):  template<class D> requires is_class_v<D> && same_as<D, remove_cv_t<D>> class range_adaptor_closure {};
#include <ranges>
struct Cl : std::ranges::range_adaptor_closure<Cl> { constexpr int operator()(int x) const { return x + 1; } };
int main() { std::ranges::range_adaptor_closure<const Cl> bad{}; (void)bad; return 0; }
