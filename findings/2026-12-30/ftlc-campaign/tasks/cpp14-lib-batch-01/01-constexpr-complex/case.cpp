// N3302 — constexpr for <complex> (C++14): complex becomes a literal type; constructor,
// real()/imag() accessors and copy assignment usable in constant expressions.
#include <complex>
#include <cstdio>

constexpr std::complex<double> cs0(1.0, 2.0);
constexpr std::complex<double> cs1(3.0, -1.5);
constexpr double re0 = cs0.real();
constexpr double im0 = cs0.imag();
static_assert(re0 == 1.0 && im0 == 2.0, "constexpr real()/imag() on a literal complex");
static_assert(cs1.real() == 3.0 && cs1.imag() == -1.5, "second literal complex");

constexpr std::complex<float> cf(0.5f, -0.25f);
static_assert(cf.real() == 0.5f && cf.imag() == -0.25f, "complex<float> literal");

constexpr std::complex<double> cpy = cs0;  // constexpr copy ctor
static_assert(cpy.imag() == 2.0, "constexpr copy");

constexpr double assign_in_constexpr() {
  std::complex<double> t(0.0, 0.0);
  t = cs1;  // complex::operator= (defaulted) is constexpr in C++14
  return t.real() + t.imag();
}
static_assert(assign_in_constexpr() == 1.5, "constexpr assignment");

constexpr double arr_sum() {
  std::complex<double> a[2] = {{1.0, 2.0}, {4.0, 5.0}};
  return a[0].real() + a[1].imag();
}
static_assert(arr_sum() == 6.0, "constexpr array of complex");

int main() {
  std::complex<double> r = cs0;
  std::printf("%.1f %.1f %.2f %.1f %.1f\n", cs0.real(), cs0.imag(), cf.real(), r.imag(), assign_in_constexpr());
  return 0;
}
