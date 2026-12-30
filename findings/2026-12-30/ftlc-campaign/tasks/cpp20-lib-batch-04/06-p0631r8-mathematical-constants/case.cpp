// P0631R8 Mathematical constants — std::numbers::pi, e, sqrt2, phi, ln2, log10e, ...
// cppreference: /mnt/sda3/diabloforum/cpp-20250209/en/cpp/numeric/constants.html
// Why: portable, type-generic (float/double/long double) mathematical constants, usable in constexpr.
#include <numbers>
#include <type_traits>
#include <cstdio>

static_assert(std::is_same_v<decltype(std::numbers::pi), const double>);
static_assert(sizeof(std::numbers::pi_v<float>) == sizeof(float));
static_assert(std::numbers::pi_v<double> > 3.14159 && std::numbers::pi_v<double> < 3.1416);
static_assert(std::numbers::e_v<long double> > 2.718L && std::numbers::e_v<long double> < 2.719L);
static_assert(std::numbers::phi_v<double> > 1.618 && std::numbers::phi_v<double> < 1.6181);
static_assert(std::numbers::ln10_v<double> > 2.302 && std::numbers::ln10_v<double> < 2.303);

int main() {
    printf("pi=%.15g e=%.15g sqrt2=%.15g sqrt3=%.15g phi=%.15g\n",
           std::numbers::pi, std::numbers::e, std::numbers::sqrt2,
           std::numbers::sqrt3, std::numbers::phi);
    printf("ln2=%.15g ln10=%.15g log2e=%.15g log10e=%.15g invpi=%.15g\n",
           std::numbers::ln2, std::numbers::ln10, std::numbers::log2e,
           std::numbers::log10e, std::numbers::inv_pi);
    printf("f=%d l=%d ok=%d\n",
           (int)(std::numbers::pi_v<float> == (float)std::numbers::pi),
           (int)(std::numbers::pi_v<long double> > std::numbers::pi_v<double>),
           (int)(std::numbers::pi > 3.141592653589793 && std::numbers::pi < 3.141592653589794));
    return 0;
}
