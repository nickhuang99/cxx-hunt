#include <complex>
constexpr double f() { std::complex<double> z(1.0, 2.0); return std::sqrt(z).real(); }
int main() { constexpr double v = f(); return (int)v; }
