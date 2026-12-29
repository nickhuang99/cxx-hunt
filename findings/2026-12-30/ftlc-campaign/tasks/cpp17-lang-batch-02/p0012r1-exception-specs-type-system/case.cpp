// P0012R1: Make exception specifications part of the type system (C++17)
// Before C++17, void() noexcept and void() were the same type; now they differ.
#include <cstdio>
#include <type_traits>

void throwing() {}
void nothrow() noexcept {}
void nothrow_false() noexcept(false) {}

using ThrowPF  = void (*)();
using NoThrowPF = void (*)() noexcept;

static_assert(std::is_same<decltype(&nothrow), NoThrowPF>::value,
              "decltype(&nothrow) must be void(*)() noexcept");
static_assert(!std::is_same<decltype(&nothrow), ThrowPF>::value,
              "noexcept function pointer is a distinct type");
static_assert(std::is_same<decltype(&throwing), ThrowPF>::value,
              "throwing fn pointer has the unqualified type");
static_assert(std::is_same<decltype(&nothrow_false), ThrowPF>::value,
              "noexcept(false) == potentially-throwing type");
static_assert(std::is_convertible<NoThrowPF, ThrowPF>::value,
              "noexcept(*)() converts to (*)()");
static_assert(!std::is_convertible<ThrowPF, NoThrowPF>::value,
              "(*)() must NOT convert to noexcept(*)()");

template <class T>
struct FnSig;
template <class R, class... A>
struct FnSig<R(A...)> { static constexpr int value = 0; };
template <class R, class... A>
struct FnSig<R(A...) noexcept> { static constexpr int value = 1; };

int main() {
    NoThrowPF q = &nothrow;      // OK
    ThrowPF  p = &nothrow;       // OK: noexcept -> potentially-throwing
    std::printf("p==&nothrow:%d q==&nothrow:%d\n", p == &nothrow, q == &nothrow);
    std::printf("sig_nothrow=%d sig_throwing=%d\n",
                FnSig<decltype(nothrow)>::value, FnSig<decltype(throwing)>::value);
    return 0;
}
