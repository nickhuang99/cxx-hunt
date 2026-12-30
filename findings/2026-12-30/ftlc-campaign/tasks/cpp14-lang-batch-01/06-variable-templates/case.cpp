// N3651 — Variable templates, C++14.
#include <cstdio>
#include <type_traits>

template <typename T> constexpr T pi = T(3.1415926535897932385);
template <typename T> T zero = T();
template <typename T> constexpr T square(T v) { return v * v; }
template <typename T> constexpr T default_value = T{};
template <typename T> T global = T(1);

template <> constexpr double pi<double> = 3.0;   // explicit specialization

struct S {
    template <typename T> static constexpr T scale = T(2);  // member variable template
};
template <typename T> struct Box { static constexpr T dim = T(3); };

int main() {
    static_assert(pi<int> == 3, "pi<int>");
    static_assert(pi<double> == 3.0, "specialized pi<double>");
    static_assert(default_value<int> == 0, "default_value<int>");
    static_assert(S::scale<int> == 2, "member variable template");
    static_assert(Box<double>::dim == 3.0, "nested variable template");
    int z = zero<int>;
    int g = global<int>;
    double p = pi<double>;
    double pf = pi<float>;
    int sc = S::scale<int>;
    double bd = Box<double>::dim;
    std::printf("zero=%d global=%d pi=%.1f pi_f=%.3f scale=%d dim=%.1f sq=%d\n",
                z, g, p, pf, sc, bd, square(5));
    return 0;
}
