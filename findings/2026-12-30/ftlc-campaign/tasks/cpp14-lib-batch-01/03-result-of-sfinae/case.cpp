// N3462 — std::result_of and SFINAE (C++14): result_of<F(Args...)> is SFINAE-friendly —
// a non-callable F / bad arity makes `type` a substitution failure instead of a hard error;
// F and ArgTypes may be incomplete / array-of-unknown-bound / void (cppreference wording).
#include <type_traits>
#include <cstdio>

struct S {
  double operator()(char, int&);
  float operator()(int);
};
struct NotCallable {};

template <class...>
struct voider { using type = void; };

template <class F, class Sig, class = void>
struct has_result : std::false_type {};
template <class F, class... Args>
struct has_result<F, void(Args...), typename voider<typename std::result_of<F(Args...)>::type>::type>
    : std::true_type {};

static_assert(has_result<S, void(int)>::value, "result_of<S(int)> exists");
static_assert(has_result<S, void(char, int&)>::value, "overloaded call exists");
static_assert(!has_result<S, void(double, int, int, int)>::value, "wrong arity -> SFINAE, not hard error");
static_assert(!has_result<NotCallable, void(int)>::value, "N3462: non-callable -> SFINAE, not hard error");
static_assert(!has_result<int, void()>::value, "non-class int -> SFINAE");

static_assert(std::is_same<std::result_of<S(int)>::type, float>::value, "S(int) -> float");
static_assert(std::is_same<std::result_of<S(char, int&)>::type, double>::value, "S(char,int&) -> double");
static_assert(std::is_same<std::result_of_t<S(int)>, float>::value, "result_of_t helper (C++14)");

// cppreference example: overload resolution on a callable type.
// f<T>(T&) is enabled only when result_of<T(int)> has a type (SFINAE); otherwise the
// non-callable overload f(U) is chosen.
template <class T>
typename std::result_of<T(int)>::type f(T& t) {
  std::printf("callable\n");
  return t(0);
}
template <class T, class U>
int f(U u) {
  std::printf("non-callable\n");
  return u;
}

// pointer to member function / data member
struct C {
  double Func(char, int&);
  int mem;
};
// C is not callable with (int): f<C>(1) must pick the non-callable overload.

static_assert(std::is_same<std::result_of<decltype(&C::Func)(C, char, int&)>::type, double>::value,
              "pointer to member function");
static_assert(std::is_same<std::result_of<decltype(&C::mem)(C&)>::type, int&>::value,
              "pointer to data member on lvalue object");

// N3462: F and ArgTypes may be incomplete, array-of-unknown-bound or (cv-qualified) void.
// The call is still required to be well-formed (S has no operator()(int*)), so the
// query must be a SFINAE failure for all three — not a hard error.
struct Incomplete;
static_assert(!has_result<S, void(Incomplete&)>::value, "incomplete ArgType -> SFINAE, not hard error");
static_assert(!has_result<S, void(Incomplete&, int)>::value, "incomplete arg, wrong arity -> SFINAE");

int main() {
  int nc = f<C>(1);    // C(int) is not callable -> the non-callable overload is chosen
  std::printf("has=%d/%d nc=%d\n", (int)has_result<S, void(int)>::value,
              (int)has_result<NotCallable, void(int)>::value, nc);
  return 0;
}
